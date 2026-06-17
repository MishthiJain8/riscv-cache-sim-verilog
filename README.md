# RISC-V CPU + Cache Simulator with Verilog Verification

Apple Hardware Technologies-aligned project focused on computer architecture, CPU simulation, cache behavior, and hardware verification.

This repo includes:
- a small RV32I-style simulator in C++
- register file and memory execution
- direct-mapped instruction/data cache modeling
- cycle, CPI, hit-rate, and instruction-mix reporting
- sample assembly programs
- Verilog ALU module and testbench

## Why this project matters

Apple Hardware Technologies roles mention computer architecture, VLSI, design verification, functional verification, firmware, C/C++, Verilog, Python, and performance modeling. This project gives you a concrete artifact across those areas.

## Quick start

```bash
make
./build/riscv-sim programs/vector_sum.rvasm
```

Expected output includes register state, cache statistics, instruction counts, total cycles, and CPI.

## Example program format

The simulator accepts a small readable assembly subset:

```asm
addi x1, x0, 5
addi x2, x0, 7
add  x3, x1, x2
halt
```

Supported instructions:
- `add`, `sub`, `and`, `or`, `xor`
- `addi`, `lw`, `sw`
- `beq`, `bne`
- `halt`

## Verilog verification

The `verilog/` folder contains:
- `alu.v`: combinational ALU
- `alu_tb.v`: self-checking testbench

Run with Icarus Verilog if installed:

```bash
iverilog -o build/alu_tb verilog/alu.v verilog/alu_tb.v
vvp build/alu_tb
```

## Resume positioning

Use this as a hardware-technology bridge project: architecture modeling, cache simulation, verification, C++, Verilog, and performance analysis.

# riscv-cache-sim-verilog
