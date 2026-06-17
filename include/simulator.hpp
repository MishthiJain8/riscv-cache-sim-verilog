#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "cache.hpp"
#include "instruction.hpp"

struct SimStats {
    std::uint64_t cycles = 0;
    std::uint64_t retired = 0;
    std::map<std::string, std::uint64_t> instruction_mix;
};

class Simulator {
public:
    Simulator();
    void load_program(Program program);
    void run();
    void print_report() const;

private:
    std::array<std::int32_t, 32> regs_{};
    std::vector<std::int32_t> memory_;
    Program program_;
    std::uint32_t pc_ = 0;
    bool halted_ = false;
    SimStats stats_;
    DirectMappedCache icache_;
    DirectMappedCache dcache_;

    void step();
    void write_reg(int reg, std::int32_t value);
    std::int32_t read_mem_word(std::uint32_t byte_address);
    void write_mem_word(std::uint32_t byte_address, std::int32_t value);
    void account_instruction(const Instruction &inst);
};

