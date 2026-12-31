#!/bin/bash
if [ $(uname -m) = "arm64" ]; then
 brew update
 # brew upgrade
 brew install gcc gdb gsed gmp libomp
fi
