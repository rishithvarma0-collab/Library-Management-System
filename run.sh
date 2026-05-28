#!/bin/bash

set -e

echo "🔧 Building project..."
rm -rf build
mkdir build && cd build
cmake ..
make -j$(nproc)

echo "🚀 Running main executable..."
./LibrarySystem
