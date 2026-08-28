#!/bin/bash

REGRESSION_SCRIPT="../dv/regressions/src/run_regression.py"
PYTHON="/usr/bin/python3"


# ============================================================
# Single Test
# ============================================================

if [ "$1" = "test" ]; then

    if [ -z "$2" ]; then
        echo "Usage: ./pinaka_regression.sh test <test_name>"
        exit 1
    fi

    env -u LD_LIBRARY_PATH "$PYTHON" \
        "$REGRESSION_SCRIPT" \
        --test "$2" "${@:2}"


# ============================================================
# Suite
# ============================================================

elif [ "$1" = "suite" ]; then

    if [ -z "$2" ]; then
        echo "Usage: ./pinaka_regression.sh suite <suite_name>"
        exit 1
    fi

    env -u LD_LIBRARY_PATH "$PYTHON" \
        "$REGRESSION_SCRIPT" \
        --suite "$2" "${@:3}"


# ============================================================
# Help
# ============================================================

elif [ "$1" = "help" ] || [ "$1" = "-h" ] || [ "$1" = "--help" ]; then

    echo ""
    echo "Pinaka Regression"
    echo "================="
    echo ""
    echo "Single test:"
    echo "  ./pinaka_regression.sh test <test_name>"
    echo ""
    echo "Suite:"
    echo "  ./pinaka_regression.sh suite <suite_name>"
    echo ""
    echo "Examples:"
    echo "  ./pinaka_regression.sh test i2c_mb_wr_test"
    echo "  ./pinaka_regression.sh suite i2c"
    echo "  ./pinaka_regression.sh suite smoke"
    echo "  ./pinaka_regression.sh suite nightly"
    echo "  ./pinaka_regression.sh suite weekly"
    echo ""


# ============================================================
# Invalid command
# ============================================================

else

    echo ""
    echo "Invalid command."
    echo ""
    echo "Usage:"
    echo "  ./pinaka_regression.sh test <test_name>"
    echo "  ./pinaka_regression.sh suite <suite_name>"
    echo ""
    exit 1

fi
