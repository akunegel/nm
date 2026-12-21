#!/usr/bin/env bash
set -euo pipefail

IMAGE_NAME="${1:-nm_tests:1.0}"

echo "Building $IMAGE_NAME..."
docker build -t "$IMAGE_NAME" .

echo "Starting interactive bash shell in $IMAGE_NAME..."
docker run -it --rm -v "$(pwd):/workspace" -w /workspace "$IMAGE_NAME" /bin/bash
