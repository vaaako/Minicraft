#!/bin/bash
-DCMAKE_TOOLCHAIN_FILE=$PSPDEV/psp/share/pspdev.cmake
source env.sh
# Initialize cmake
psp-cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/
