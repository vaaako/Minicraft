# Beetleventure
A [Minicraft](https://en.wikipedia.org/wiki/Minicraft) inspired game made from scratch for the PSP

# Project files
- `setup.sh`: Install PSP SDK
- `env.sh`: Set up SDK path
- `build.sh`: Compile source code

`.clangd` is configurated to ignore `-G0` flag and suppress *"macro '__GLIBC_USE' is not defined"* error

# Compiling
Install the PSP SDK with `setup.sh` and run `build.sh`. You should get `EBOOT.PBP` on `build/` folder
