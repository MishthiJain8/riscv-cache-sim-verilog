#!/usr/bin/env bash
set -euo pipefail

make
./build/riscv-sim programs/vector_sum.rvasm

