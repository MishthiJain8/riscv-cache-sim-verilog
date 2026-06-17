#include "parser.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

namespace {

std::string trim(std::string text) {
    auto not_space = [](unsigned char ch) { return !std::isspace(ch); };
    text.erase(text.begin(), std::find_if(text.begin(), text.end(), not_space));
    text.erase(std::find_if(text.rbegin(), text.rend(), not_space).base(), text.end());
    return text;
}

std::vector<std::string> tokenize(std::string line) {
    std::replace(line.begin(), line.end(), ',', ' ');
    std::replace(line.begin(), line.end(), '(', ' ');
    std::replace(line.begin(), line.end(), ')', ' ');
    std::istringstream in(line);
    std::vector<std::string> tokens;
    std::string token;
    while (in >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int reg_index(const std::string &token) {
    if (token.size() < 2 || token[0] != 'x') {
        throw std::runtime_error("Expected register like x1, got: " + token);
    }
    int value = std::stoi(token.substr(1));
    if (value < 0 || value > 31) {
        throw std::runtime_error("Register out of range: " + token);
    }
    return value;
}

Op parse_op(const std::string &op) {
    static const std::unordered_map<std::string, Op> ops = {
        {"add", Op::Add}, {"sub", Op::Sub}, {"and", Op::And}, {"or", Op::Or},
        {"xor", Op::Xor}, {"addi", Op::Addi}, {"lw", Op::Lw}, {"sw", Op::Sw},
        {"beq", Op::Beq}, {"bne", Op::Bne}, {"halt", Op::Halt},
    };
    auto it = ops.find(op);
    if (it == ops.end()) {
        throw std::runtime_error("Unsupported opcode: " + op);
    }
    return it->second;
}

} // namespace

Program parse_program(const std::string &path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Could not open program: " + path);
    }

    Program program;
    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        line_number++;
        auto comment = line.find('#');
        if (comment != std::string::npos) {
            line = line.substr(0, comment);
        }
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        auto tokens = tokenize(line);
        Instruction inst;
        inst.source = line;
        inst.op = parse_op(tokens.at(0));

        try {
            switch (inst.op) {
            case Op::Add:
            case Op::Sub:
            case Op::And:
            case Op::Or:
            case Op::Xor:
                inst.rd = reg_index(tokens.at(1));
                inst.rs1 = reg_index(tokens.at(2));
                inst.rs2 = reg_index(tokens.at(3));
                break;
            case Op::Addi:
                inst.rd = reg_index(tokens.at(1));
                inst.rs1 = reg_index(tokens.at(2));
                inst.imm = std::stoi(tokens.at(3));
                break;
            case Op::Lw:
                inst.rd = reg_index(tokens.at(1));
                inst.imm = std::stoi(tokens.at(2));
                inst.rs1 = reg_index(tokens.at(3));
                break;
            case Op::Sw:
                inst.rs2 = reg_index(tokens.at(1));
                inst.imm = std::stoi(tokens.at(2));
                inst.rs1 = reg_index(tokens.at(3));
                break;
            case Op::Beq:
            case Op::Bne:
                inst.rs1 = reg_index(tokens.at(1));
                inst.rs2 = reg_index(tokens.at(2));
                inst.imm = std::stoi(tokens.at(3));
                break;
            case Op::Halt:
                break;
            }
        } catch (const std::out_of_range &) {
            throw std::runtime_error("Bad instruction at line " + std::to_string(line_number) + ": " + line);
        }

        program.instructions.push_back(inst);
    }

    return program;
}

