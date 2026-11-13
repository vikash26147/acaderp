#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
echo "Cleaning previous build..."
make clean
echo "Building project..."
make
echo "Running test cases..."
make test
echo "All test cases passed."
