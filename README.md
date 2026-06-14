# TODO
- Instead of saturation inside colorize, put saturation on script

# Beetleventure
A [Minicraft](https://en.wikipedia.org/wiki/Minicraft) inspired game made from scratch for the PSP

This code is **heavily** inspired by the original port on [konchunas/minecraft-psp](https://github.com/konchunas/minicraft-psp)

# Project files
- `setup.sh`: Install PSP SDK using [PSPDEV](https://github.com/pspdev/pspdev)
- `env.sh`: Set up SDK path
- `build.sh`: Compile source code

`.clangd` is configurated to ignore `-G0` flag and suppress some erros that are caused by conflicts with `oslib`

# Compiling
Install the PSP SDK with `setup.sh` and run `build.sh`. You should get the `EBOOT.PBP` file on `build/` folder

# Some notes about the code
**Inspiration**

**Colors**
Colorization has a more intuitive system, making the colors a bit more saturated

**Tiles**
In this case, I'm not using inheritance to avoid lookups in the vtable for multiple tiles in the scene per frame. The [`World`](src/worldgen/world.cpp) class iterates over visible tiles and run a switch-case instead to render the tiles

**Water Animation**
Water animation is a bit different from the original port

