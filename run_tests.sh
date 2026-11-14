
#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

echo "Cleaning previous build..."
make clean

echo "Building project..."
make

echo "Running unit and integration tests..."
make test

echo "All tests passed successfully!"
