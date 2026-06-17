#include <exception>
#include <iostream>

#include "parser.hpp"
#include "simulator.hpp"

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Usage: riscv-sim <program.rvasm>\n";
        return 1;
    }

    try {
        Program program = parse_program(argv[1]);
        Simulator simulator;
        simulator.load_program(std::move(program));
        simulator.run();
        simulator.print_report();
    } catch (const std::exception &error) {
        std::cerr << "error: " << error.what() << "\n";
        return 1;
    }

    return 0;
}

