#!/usr/bin/env bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
INPUT_FILE="$1"

if [ -z "$INPUT_FILE" ]; then
    echo "Status: ERROR"
    echo "Error: no input file provided"
    exit 1
fi

if [ ! -f "$INPUT_FILE" ]; then
    echo "Status: ERROR"
    echo "Error: cannot open or empty file: $INPUT_FILE"
    exit 1
fi

INPUT_FILE="$(cd "$(dirname "$INPUT_FILE")" && pwd)/$(basename "$INPUT_FILE")"

cd "$SCRIPT_DIR" || exit 1

make >/dev/null 2>&1
if [ $? -ne 0 ]; then
    echo "Status: ERROR"
    echo "Error: build failed"
    exit 1
fi

./minischeme "$INPUT_FILE"
