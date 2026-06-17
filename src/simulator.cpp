#include "simulator.hpp"

#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {

std::string op_name(Op op) {
    switch (op) {
    case Op::Add: return "add";
    case Op::Sub: return "sub";
    case Op::And: return "and";
    case Op::Or: return "or";
    case Op::Xor: return "xor";
    case Op::Addi: return "addi";
    case Op::Lw: return "lw";
    case Op::Sw: return "sw";
    case Op::Beq: return "beq";
    case Op::Bne: return "bne";
    case Op::Halt: return "halt";
    }
    return "unknown";
}

} // namespace

Simulator::Simulator()
    : memory_(1024, 0), icache_(32, 16), dcache_(32, 16) {
    for (int i = 0; i < 32; ++i) {
        regs_[i] = 0;
    }

    for (int i = 0; i < 32; ++i) {
        memory_[i] = i + 1;
    }
}

void Simulator::load_program(Program program) {
    program_ = std::move(program);
    pc_ = 0;
    halted_ = false;
}

void Simulator::run() {
    while (!halted_) {
        if (pc_ >= program_.instructions.size()) {
            throw std::runtime_error("PC ran past program without halt");
        }
        step();
    }
}

void Simulator::step() {
    const Instruction &inst = program_.instructions.at(pc_);
    const std::uint32_t instruction_address = pc_ * 4;
    const bool icache_hit = icache_.access(instruction_address);
    stats_.cycles += icache_hit ? 1 : 8;

    std::uint32_t next_pc = pc_ + 1;

    switch (inst.op) {
    case Op::Add:
        write_reg(inst.rd, regs_[inst.rs1] + regs_[inst.rs2]);
        break;
    case Op::Sub:
        write_reg(inst.rd, regs_[inst.rs1] - regs_[inst.rs2]);
        break;
    case Op::And:
        write_reg(inst.rd, regs_[inst.rs1] & regs_[inst.rs2]);
        break;
    case Op::Or:
        write_reg(inst.rd, regs_[inst.rs1] | regs_[inst.rs2]);
        break;
    case Op::Xor:
        write_reg(inst.rd, regs_[inst.rs1] ^ regs_[inst.rs2]);
        break;
    case Op::Addi:
        write_reg(inst.rd, regs_[inst.rs1] + inst.imm);
        break;
    case Op::Lw: {
        const auto address = static_cast<std::uint32_t>(regs_[inst.rs1] + inst.imm);
        const bool hit = dcache_.access(address);
        stats_.cycles += hit ? 1 : 12;
        write_reg(inst.rd, read_mem_word(address));
        break;
    }
    case Op::Sw: {
        const auto address = static_cast<std::uint32_t>(regs_[inst.rs1] + inst.imm);
        const bool hit = dcache_.access(address);
        stats_.cycles += hit ? 1 : 12;
        write_mem_word(address, regs_[inst.rs2]);
        break;
    }
    case Op::Beq:
        if (regs_[inst.rs1] == regs_[inst.rs2]) {
            next_pc = static_cast<std::uint32_t>(static_cast<int>(pc_) + inst.imm);
            stats_.cycles += 2;
        }
        break;
    case Op::Bne:
        if (regs_[inst.rs1] != regs_[inst.rs2]) {
            next_pc = static_cast<std::uint32_t>(static_cast<int>(pc_) + inst.imm);
            stats_.cycles += 2;
        }
        break;
    case Op::Halt:
        halted_ = true;
        break;
    }

    account_instruction(inst);
    regs_[0] = 0;
    stats_.retired++;
    pc_ = next_pc;
}

void Simulator::write_reg(int reg, std::int32_t value) {
    if (reg != 0) {
        regs_[reg] = value;
    }
}

std::int32_t Simulator::read_mem_word(std::uint32_t byte_address) {
    if (byte_address % 4 != 0) {
        throw std::runtime_error("Unaligned memory read");
    }
    const std::uint32_t index = byte_address / 4;
    if (index >= memory_.size()) {
        throw std::runtime_error("Memory read out of range");
    }
    return memory_[index];
}

void Simulator::write_mem_word(std::uint32_t byte_address, std::int32_t value) {
    if (byte_address % 4 != 0) {
        throw std::runtime_error("Unaligned memory write");
    }
    const std::uint32_t index = byte_address / 4;
    if (index >= memory_.size()) {
        throw std::runtime_error("Memory write out of range");
    }
    memory_[index] = value;
}

void Simulator::account_instruction(const Instruction &inst) {
    stats_.instruction_mix[op_name(inst.op)]++;
}

void Simulator::print_report() const {
    const auto &is = icache_.stats();
    const auto &ds = dcache_.stats();
    const double cpi = stats_.retired == 0 ? 0.0 : static_cast<double>(stats_.cycles) / stats_.retired;

    std::cout << "RISC-V Simulation Report\n";
    std::cout << "========================\n";
    std::cout << "Retired instructions: " << stats_.retired << "\n";
    std::cout << "Total cycles: " << stats_.cycles << "\n";
    std::cout << "CPI: " << std::fixed << std::setprecision(3) << cpi << "\n\n";

    std::cout << "Key registers\n";
    for (int i = 0; i <= 8; ++i) {
        std::cout << "x" << i << " = " << regs_[i] << "\n";
    }

    std::cout << "\nInstruction mix\n";
    for (const auto &[name, count] : stats_.instruction_mix) {
        std::cout << name << ": " << count << "\n";
    }

    std::cout << "\nCache stats\n";
    std::cout << "I-cache accesses: " << is.accesses << ", hits: " << is.hits
              << ", misses: " << is.misses << ", hit rate: " << is.hit_rate() << "\n";
    std::cout << "D-cache accesses: " << ds.accesses << ", hits: " << ds.hits
              << ", misses: " << ds.misses << ", hit rate: " << ds.hit_rate() << "\n";
}

