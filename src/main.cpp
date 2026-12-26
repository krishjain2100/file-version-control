#include "command_line.hpp"
#include <iostream>

int main() {
    std::cout << "Program Started: Type 'END' to finish.\n";
    CommandLine(std::cin, std::cout).run();
    std::cout << "Program End\n";
}
