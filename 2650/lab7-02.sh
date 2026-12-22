#!/bin/bash

if [ $# -eq 0 ]; then
    echo "Usage: $0 <filename.cpp>"
    exit 1
fi

CPP_FILE="$1"

if [ ! -f "$CPP_FILE" ]; then
    echo "Error: File '$CPP_FILE' not found."
    exit 1
fi

g++ "$CPP_FILE" -o program 2>/dev/null

if [ $? -eq 0 ]; then
    echo "Compile successful"
else
    echo "Compile failed"
fi
