"""Wavetable extractor CLI.

Reads HM64's PtrTablesV2 wave bank from the ROM and emits canonical SDK
source artifacts (`.inst` manifest + per-sound `.aifc` + `.wav` previews):

    python -m libhm64.audio.wavetable.extractor --out assets/audio/wavetable

The ROM offsets mirror the `waveTablePointer` and `waveTableData` segments in
config/<region>/splat.<region>.yaml; both have `extract: false` because this extractor
takes their place in the build.
"""
import argparse
import sys
from pathlib import Path

from libhm64.audio.wavetable import container, adpcm, aifc, inst, sf2_writer
from libhm64.common import rom
from libhm64.common.paths import REGIONS, baserom_path


# The bin files include trailing padding bytes that aren't part of the V2 bank format —
# see container.POINTER_TRAILER / DATA_TRAILER for the canonical values
# that pack() always emits at the end.
# Per region: pointer start, data start (= pointer end), data end (next segment, `opening`).
ROM_OFFSETS = {
    "us": (0xE93080, 0xE99910, 0xFD8510),
    "jp": (0xE80200, 0xE86A90, 0xFC5690),
}


def extract(out_dir: Path, sf2_path: Path = None, sf2_layout: str = "gm",
            root_transpose: int = sf2_writer.DEFAULT_ROOT_TRANSPOSE,
            region: str = "us") -> int:
    pointer_start, data_start, data_end = ROM_OFFSETS[region]
    pointer_bytes = rom.read_bytes(pointer_start, data_start)
    data_bytes    = rom.read_bytes(data_start,    data_end)
    bank = container.parse(pointer_bytes, data_bytes)
    print(f"parsed bank: {bank.name!r}, {len(bank.instruments)} instruments")

    sounds_dir = out_dir / "sounds"
    sounds_dir.mkdir(parents=True, exist_ok=True)

    n_written = 0
    n_skipped = 0
    for idx, instrument in enumerate(bank.instruments):
        if not instrument.sound.adpcm_bytes:
            n_skipped += 1
            continue
        aifc_path = sounds_dir / f"{idx:03d}.aifc"
        aifc.write_aifc(aifc_path, instrument.sound, bank.sample_rate)
        wav_path = sounds_dir / f"{idx:03d}.wav"
        try:
            samples = adpcm.decode(instrument.sound.adpcm_bytes, instrument.sound.codebook)
            adpcm.write_wav(wav_path, samples, bank.sample_rate)
        except Exception as e:
            print(f"WARN: instrument {idx}: WAV decode failed: {e}", file=sys.stderr)
        n_written += 1

    inst_path = out_dir / f"{bank.name.split('.')[0]}.inst"
    inst_path.write_text(inst.emit_inst_text(bank))

    print(f"wrote {n_written} instruments ({n_skipped} empty slots skipped)")
    print(f"  AIFC + WAV pairs in: {sounds_dir}")
    print(f"  bank manifest:       {inst_path}")

    if sf2_path is not None:
        sf2_path.parent.mkdir(parents=True, exist_ok=True)
        sf2_path.write_bytes(
            sf2_writer.build_sf2(bank, layout=sf2_layout, root_transpose=root_transpose))
        print(f"  SF2 soundfont:       {sf2_path} (layout={sf2_layout})")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(prog="libhm64.audio.wavetable.extractor")
    ap.add_argument("--out", required=True, type=Path,
                    help="output directory (will be created)")
    ap.add_argument("--region", choices=REGIONS, default="us",
                    help="ROM region: selects the wave bank offsets and default baserom (default: us)")
    ap.add_argument("--rom", type=Path, default=None,
                    help="override ROM path (defaults to baserom.<region>.z64 in repo root)")
    ap.add_argument("--sf2", type=Path, default=None,
                    help="also emit an SF2 soundfont at this path")
    ap.add_argument("--layout", choices=("gm", "game"), default="gm",
                    help="SF2 preset layout: 'gm' (General MIDI order, default) "
                         "or 'game' (raw game-instrument order)")
    ap.add_argument("--root-transpose", type=int,
                    default=sf2_writer.DEFAULT_ROOT_TRANSPOSE,
                    help="semitone transpose baked into SF2 sample roots to match "
                         "converter.py's note offset (default 12; audition and tweak)")
    args = ap.parse_args(argv)

    rom.set_rom_path(args.rom if args.rom is not None else baserom_path(args.region))

    return extract(args.out, sf2_path=args.sf2, sf2_layout=args.layout,
                   root_transpose=args.root_transpose, region=args.region)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
