#!/usr/bin/env bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TESTS_DIR="$SCRIPT_DIR/tests/public"
CHALLENGES_DIR="$SCRIPT_DIR/challenges"

PROC_RUNNER="$SCRIPT_DIR/procedural/run.sh"
OOP_RUNNER="$SCRIPT_DIR/oop/run.sh"
FUNC_RUNNER="$SCRIPT_DIR/functional/run.sh"

usage() {
    echo "Usage:"
    echo "  ./run_all.sh list-cases"
    echo "  ./run_all.sh run-case <implementation> <file>"
    echo "  ./run_all.sh compare-case <file>"
    echo "  ./run_all.sh demo"
    echo ""
    echo "Implementations: procedural | oop | functional"
    exit 1
}

dispatch() {
    local impl="$1"
    local file="$2"

    case "$impl" in
        procedural)
            bash "$PROC_RUNNER" "$file"
            ;;
        oop)
            bash "$OOP_RUNNER" "$file"
            ;;
        functional)
            bash "$FUNC_RUNNER" "$file"
            ;;
        *)
            echo "Status: ERROR"
            echo "Error: unknown implementation '$impl'"
            ;;
    esac
}

cmd_list_cases() {
    echo "============================================================"
    echo "Available MiniScheme Test Cases"
    echo "============================================================"
    echo ""

    if [ -d "$TESTS_DIR" ]; then
        echo "[ Public Tests ]"
        find "$TESTS_DIR" -type f -name "*.scm" | sort | while read -r f; do
            echo "  ${f#$SCRIPT_DIR/}"
        done
        echo ""
    fi

    if [ -d "$CHALLENGES_DIR" ]; then
        echo "[ Challenge Tests ]"
        find "$CHALLENGES_DIR" -type f -name "*.scm" | sort | while read -r f; do
            echo "  ${f#$SCRIPT_DIR/}"
        done
        echo ""
    fi
}

cmd_run_case() {
    local impl="$1"
    local file="$2"

    if [ -z "$impl" ] || [ -z "$file" ]; then
        usage
    fi

    if [ ! -f "$file" ]; then
        echo "Error: file not found: $file"
        exit 1
    fi

    echo "============================================================"
    echo "Implementation: $impl"
    echo "Case: ${file#$SCRIPT_DIR/}"
    echo "============================================================"

    dispatch "$impl" "$file"
    echo ""
}

cmd_compare_case() {
    local file="$1"

    if [ -z "$file" ]; then
        usage
    fi

    if [ ! -f "$file" ]; then
        echo "Error: file not found: $file"
        exit 1
    fi

    echo "============================================================"
    echo "Compare Case: ${file#$SCRIPT_DIR/}"
    echo "============================================================"
    echo ""

    for impl in procedural oop functional; do
        echo "[$impl]"
        dispatch "$impl" "$file"
        echo ""
    done
}

cmd_demo() {
    echo "============================================================"
    echo "MiniScheme Checkpoint 2 Demo"
    echo "============================================================"
    echo ""

    local demo_cases=(
        "$TESTS_DIR/core_01.scm"
        "$TESTS_DIR/bool_01.scm"
        "$TESTS_DIR/let_01.scm"
        "$TESTS_DIR/lambda_01.scm"
    )

    for file in "${demo_cases[@]}"; do
        if [ -f "$file" ]; then
            echo "------------------------------------------------------------"
            echo "Running procedural on ${file#$SCRIPT_DIR/}"
            echo "------------------------------------------------------------"
            bash "$PROC_RUNNER" "$file"
            echo ""
        fi
    done

    echo "------------------------------------------------------------"
    echo "Progress check for other implementations"
    echo "------------------------------------------------------------"
    echo ""

    local sample_file=""
    for f in "$TESTS_DIR"/*.scm; do
        if [ -f "$f" ]; then
            sample_file="$f"
            break
        fi
    done

    if [ -n "$sample_file" ]; then
        echo "[oop]"
        bash "$OOP_RUNNER" "$sample_file"
        echo ""

        echo "[functional]"
        bash "$FUNC_RUNNER" "$sample_file"
        echo ""
    fi
}

if [ $# -eq 0 ]; then
    usage
fi

COMMAND="$1"
shift

case "$COMMAND" in
    list-cases)
        cmd_list_cases
        ;;
    run-case)
        cmd_run_case "$1" "$2"
        ;;
    compare-case)
        cmd_compare_case "$1"
        ;;
    demo)
        cmd_demo
        ;;
    *)
        usage
        ;;
esac
