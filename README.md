# Harvest Moon 64 Decomp - Dev-QOL

## Overview

This is a development branch set up to support modding out-of-the-box with some additional QOL changes already implemented. On Linux (Debian/Ubuntu)/WSL/Posix, simply run `./tools/setup.sh`, `make extract`, and `make -j4` to get started.

Currently supported modding workflows:
- All code changes
- Text editing and new texts (simply edit an existing text and rebuild the game)
- Cutscene editing and new cutscenes
- Dialogue logic editing and additional dialogues
- Audio sequence replacement
- Instrument soundbank editing

QOL implementations:
- Day clock advances at 80% of the original game speed
- Farm ranking screen accessible in game select menu
- Music continues playing unless the entered map contains a different theme
- Naming screen music doesn't restart across screens during new game naming 
- Adds compression of map and sprite assets, saving 6.56 MiB, or a total of ~41% of the space of the 16MB cartridge
- Use cached pointers wherever possible, reducing up to 50% of RAM lookups across translation units
- Fix map loading bug caused by redundant/unnecessary ground object function calls
- Sowing seeds while raining automatically waters them 
- Added new ocarina playing mode (use d-pad up after acquiring the ocarina)

Replacing other assets (maps, sprites, animations, fonts) is fully supported in theory, but tooling to create/modify these assets is still in progress.

For this branch, `make extract` should only be run once. If needed, `make clean-all-dangerous` can be run, which will remove all texts (losing any edits). Note that the original dialogue bytecode relies on hardcoded text indexes, so removing or changing existing texts may result in breaking the game. This also applies to hardcoded references to texts in the game code itself as well as the cutscene DSL.

Basic changes to the development branch:
- Removing unused assets (sprites, maps, texts) and unused files
- Commenting out unused functions
- Fixing of fake matches to enhance readability

Note that you may run into performance issues when emulating non-matching builds. This is because many emulators hardcode game-specific graphics and overclocking settings that get applied when a game matches a known hash. Check your emulator's settings for vanilla Harvest Moon 64 and make sure those are applied when your mod is loaded.

This branch has been tested on real hardware and should be robust. If you run into any issues, please raise an issue.

## Building with modern GCC

`make -j4 MODERN_GCC=1` compiles the game and all the libraries with the system `mips-linux-gnu-gcc` instead of KMC GCC 2.7.2. Tested with GCC 14.2, in an emulator only.

Object files from the two compilers don't mix, and `make` doesn't notice the switch. Run `rm -rf build/src build/lib` before changing from one to the other.

### Windows without WSL

The modern GCC build also works natively on Windows, from Git Bash. You need `make`, a host `gcc` (e.g. MinGW), Python 3, and a `mips64-elf` toolchain, such as `gcc-toolchain-mips64-win64.zip` from the [libdragon releases](https://github.com/DragonMinded/libdragon/releases). Add the toolchain's `bin` directory to your `PATH`, then:

```bash
python -m pip install -r tools/requirements.txt
gcc -o tools/build/mkldscript tools/build/mkldscript.c tools/build/spec.c tools/build/util.c
make extract PYTHON=python
make -j4 MODERN_GCC=1 CROSS=mips64-elf- PYTHON=python MKLDSCRIPT=tools/build/mkldscript.exe
```

### Music

See the README at `tools/modding/music` for more details for converting and inserting MIDI into existing song slots.

### Cutscenes

If you're using an AI agent, you can use the Claude skill at `.claude/skills/hm64-cutscene-dsl/SKILL.md` to aid with creating or modifying cutscene DSL and adding it into the game.
