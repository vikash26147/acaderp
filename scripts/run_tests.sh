#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
make clean
make
make test
printf '' | ./acaderp
echo "All available tests passed."
