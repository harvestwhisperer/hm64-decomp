#!/usr/bin/env python3
"""
Check that a change to libhm64 leaves the tools' output byte-identical.

Runs every libhm64 command line twice, once with the tools from a git revision and
once with the tools in the working tree, then compares all the files they wrote:

    python3 tools/libhm64/tests/compare_outputs.py                     # against master
    python3 tools/libhm64/tests/compare_outputs.py --base HEAD
    python3 tools/libhm64/tests/compare_outputs.py --only text fonts
    python3 tools/libhm64/tests/compare_outputs.py --jobs 6            # faster, more CPU

Each run gets its own throwaway copy of the repo (src, include, tools) in a temporary
directory, so nothing here writes to the real assets/, src/ or build/. Both runs use the
working tree's src and include. Only the tools differ. Commands run at low priority.

Needs baserom.us.z64 and baserom.jp.z64 at the repo root. Exits 1 if anything differs or if
a command fails with the working tree's tools. This doesn't replace `make`, which checks the ROM.
"""

import argparse
import filecmp
import os
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from functools import partial
from pathlib import Path
from typing import Callable, Dict, List

REPO_ROOT = Path(__file__).resolve().parents[3]
REGIONS = ('us', 'jp')

# What the tools need from tools/. sf2_writer reads the instrument map in modding/music.
TOOL_PATHS = ['tools/libhm64', 'tools/modding/music']

# Same include paths as CUTSCENE_CPP_INCLUDES in Makefile.common
CUTSCENE_CPP = [
    'gcc', '-E', '-P', '-x', 'c',
    '-I', 'src/buffers', '-I', 'src/game', '-I', 'src/assetIndices',
    '-I', 'src/data/animation/entityAnimationScripts',
]
CUTSCENE_CPP_JP = ['-D_JP=1', '-include', 'include/jp_symbol_aliases.h']


class Run:
    """One copy of the repo, and the commands run in it."""

    def __init__(self, root: Path):
        self.root = root
        self.failed: List[str] = []
        self.env = {**os.environ, 'PYTHONPATH': 'tools', 'PYTHONDONTWRITEBYTECODE': '1'}

    def tool(self, module: str, *args: str, stdin: bytes = b'') -> None:
        """Run `python -m libhm64.<module> <args>`."""
        command = [sys.executable, '-m', f'libhm64.{module}', *args]
        result = subprocess.run(command, cwd=self.root, env=self.env, input=stdin,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if result.returncode != 0:
            output = result.stdout.decode(errors='replace').strip().splitlines()
            self.failed.append(f"{module} {' '.join(args)}: {output[-1] if output else 'no output'}")

    def make_dir(self, path: str) -> str:
        (self.root / path).mkdir(parents=True, exist_ok=True)
        return path

    def glob(self, pattern: str) -> List[Path]:
        return sorted(path.relative_to(self.root) for path in self.root.glob(pattern))


def run_fonts(run: Run) -> None:
    for region in REGIONS:
        run.tool('fonts.extractor', '--region', region, '--output-dir', f'out/{region}/font')
        run.tool('fonts.assembler', '--assets-dir', f'out/{region}/font', '--output-dir', f'out/{region}/font_bin')
    run.tool('fonts.png_exporter', 'extract_all', '--output', run.make_dir('out/us/font_png/characters'))
    run.tool('fonts.png_exporter', 'extract_all_palettes', '--output', run.make_dir('out/us/font_png/sheets'))


def run_maps(run: Run, region: str) -> None:
    run.tool('maps.png_exporter', 'all', '--region', region, '--output-dir', f'out/{region}/maps')


def run_sprites(run: Run, region: str) -> None:
    run.tool('sprites.extractor', 'extract_all', '--region', region, '-o', f'out/{region}/sprites')
    run.tool('sprites.assembler', 'assemble_all', f'out/{region}/sprites', f'out/{region}/sprite_bin')


def run_text(run: Run, name: str, *args: str) -> None:
    run.tool('text.extractor', 'extract_all', '-o', f'out/{name}', *args)
    asm_dir = run.make_dir(f'out/{name}_asm')
    modding = ['--modding'] if '--modding' in args else []
    for bank in run.glob(f'out/{name}/*/'):
        run.tool('text.transpiler', 'transpile', str(bank), '-n', f'{bank.name}Text',
                 '-o', f'{asm_dir}/', *modding)


def run_dialogues(run: Run) -> None:
    out = run.make_dir('out/dialogues')
    for source in run.glob('src/bytecode/dialogues/**/*.dialogue'):
        run.tool('dialogues.transpiler', 'transpile', str(source), '-n', source.stem, '-o', f'{out}/')


def run_cutscene_extraction(run: Run, region: str) -> None:
    asm_dir = run.make_dir(f'out/{region}/cutscenes_extracted')
    run.tool('cutscenes.extractor', '--all', '--region', region, '-d', asm_dir)
    for asm in run.glob(f'{asm_dir}/*.s'):
        run.tool('cutscenes.asm_to_dsl', str(asm), '-o', str(asm.with_suffix('.cutscene')))


def run_cutscene_transpiler(run: Run, region: str) -> None:
    out = run.make_dir(f'out/{region}/cutscenes')
    for source in run.glob('src/bytecode/cutscenes/*.cutscene'):
        cpp = list(CUTSCENE_CPP)
        if region == 'jp':
            cpp += CUTSCENE_CPP_JP
            jp_source = source.parent / 'jp' / source.name
            if (run.root / jp_source).exists():
                source = jp_source
        dsl = subprocess.run([*cpp, '-w', str(source)], cwd=run.root, check=True, stdout=subprocess.PIPE).stdout
        run.tool('cutscenes.transpiler', '-', '-n', source.stem, '-o', f'{out}/{source.stem}.s', stdin=dsl)


def run_audio(run: Run) -> None:
    out = run.make_dir('out/audio')
    inst = f'{out}/wavetable/BOKUJO01.inst'
    run.tool('audio.wavetable.extractor', '--out', f'{out}/wavetable')
    run.tool('audio.wavetable.repacker', '--inst', inst, '--sounds-dir', f'{out}/wavetable/sounds',
             '--out-pointer', f'{out}/waveTablePointer.bin', '--out-data', f'{out}/waveTableData.bin')
    for layout in ('gm', 'game'):
        run.tool('audio.wavetable.sf2_writer', '--inst', inst, '--out', f'{out}/{layout}.sf2',
                 '--layout', layout, '--root-transpose', '12')
    run.tool('audio.sfx.transpiler', 'transpile', 'src/bytecode/sfxs/sfx.sfx', '-o', f'{out}/sfx.inc.c')


def run_animations(run: Run) -> None:
    # These always write to assets/ and src/ under the repo root: here, the throwaway copy.
    run.tool('sprites.extractor', 'extract_all', '--region', 'us')
    run.tool('animations.gif_builder')
    run.tool('animations.extractor', '--all')
    run.tool('animations.exporter', '--all')


# Each module's commands, split into parts that don't depend on each other.
MODULES: Dict[str, List[Callable[[Run], None]]] = {
    'fonts': [run_fonts],
    'maps': [partial(run_maps, region=region) for region in REGIONS],
    'sprites': [partial(run_sprites, region=region) for region in REGIONS],
    'text': [
        lambda run: run_text(run, 'us/text', '--region', 'us'),
        lambda run: run_text(run, 'jp/text', '--region', 'jp'),
        lambda run: run_text(run, 'us/text_modding', '--region', 'us', '--modding'),
    ],
    'dialogues': [run_dialogues],
    'cutscenes': [partial(part, region=region) for region in REGIONS
                  for part in (run_cutscene_extraction, run_cutscene_transpiler)],
    'audio': [run_audio],
    'animations': [run_animations],
}


def make_root(root: Path, revision: str = None) -> Run:
    """Copy what the tools read into `root`, with tools/ from `revision` or the working tree."""
    root.mkdir()
    for name in ('src', 'include'):
        shutil.copytree(REPO_ROOT / name, root / name)
    for region in REGIONS:
        (root / f'baserom.{region}.z64').symlink_to(REPO_ROOT / f'baserom.{region}.z64')

    if revision is None:
        for path in TOOL_PATHS:
            shutil.copytree(REPO_ROOT / path, root / path, ignore=shutil.ignore_patterns('__pycache__'))
    else:
        archive = subprocess.run(['git', 'archive', revision, *TOOL_PATHS],
                                 cwd=REPO_ROOT, check=True, stdout=subprocess.PIPE).stdout
        subprocess.run(['tar', '-x', '-C', str(root)], input=archive, check=True)

    return Run(root)


def list_outputs(root: Path) -> set:
    return {path.relative_to(root) for path in root.rglob('*')
            if path.is_file() and path.relative_to(root).parts[0] != 'tools'}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--base', default='master', help='git revision to compare with (default: master)')
    parser.add_argument('--only', nargs='+', choices=MODULES, metavar='MODULE',
                        help=f"modules to run (default: all of {', '.join(MODULES)})")
    parser.add_argument('--jobs', '-j', type=int, default=2, help='commands to run at once (default: 2)')
    parser.add_argument('--keep', action='store_true', help='keep the temporary directory')
    args = parser.parse_args()

    missing = [f'baserom.{region}.z64' for region in REGIONS if not (REPO_ROOT / f'baserom.{region}.z64').is_file()]
    if missing:
        parser.error(f"missing at the repo root: {', '.join(missing)}")

    os.nice(19)
    temp_dir = Path(tempfile.mkdtemp(prefix='libhm64-compare-'))
    try:
        old = make_root(temp_dir / 'old', args.base)
        new = make_root(temp_dir / 'new')

        names = args.only or list(MODULES)
        print(f"running {', '.join(names)}...", flush=True)
        # animations runs after the rest: it overwrites headers that text and cutscenes read.
        for batch in ([name for name in names if name != 'animations'],
                      [name for name in names if name == 'animations']):
            with ThreadPoolExecutor(args.jobs) as pool:
                futures = [pool.submit(part, run) for name in batch for part in MODULES[name] for run in (old, new)]
            for future in futures:
                future.result()

        old_files, new_files = list_outputs(old.root), list_outputs(new.root)
        problems = [f'only written by {args.base}: {path}' for path in sorted(old_files - new_files)]
        problems += [f'only written by the working tree: {path}' for path in sorted(new_files - old_files)]
        problems += [f'differs: {path}' for path in sorted(old_files & new_files)
                     if not filecmp.cmp(old.root / path, new.root / path, shallow=False)]
        problems += [f'failed: {command}' for command in new.failed]

        for problem in problems[:50]:
            print(problem)
        if len(problems) > 50:
            print(f'... and {len(problems) - 50} more')

        written = [path for path in new_files if path.parts[0] in ('out', 'assets')]
        print(f'{len(written)} files written, {len(problems)} problems')
        return 1 if problems else 0
    finally:
        if args.keep:
            print(f'kept {temp_dir}')
        else:
            shutil.rmtree(temp_dir)


if __name__ == '__main__':
    sys.exit(main())
