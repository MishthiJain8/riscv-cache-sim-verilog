#pragma once

#include <cstdint>
#include <string>
#include <vector>

enum class Op {
    Add,
    Sub,
    And,
    Or,
    Xor,
    Addi,
    Lw,
    Sw,
    Beq,
    Bne,
    Halt,
};

struct Instruction {
    Op op;
    int rd = 0;
    int rs1 = 0;
    int rs2 = 0;
    int imm = 0;
    std::string source;
};

struct Program {
    std::vector<Instruction> instructions;
};

