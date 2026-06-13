#!/bin/bash

set -e

source env.sh
# Initialize cmake
psp-cmake -S . -B build
cmake --build build/
