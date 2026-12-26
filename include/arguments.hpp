#pragma once

#include <string>

// Reads the parts of a command from left to right. Each function throws a CommandError if its
// part is missing.
class Arguments {
public:
    explicit Arguments(std::string line) : line_(std::move(line)) {}

    std::string word();
    // A word that must be a whole number; otherwise the error says `message`.
    int number(const std::string &message);
    // Everything after the space that follows the last word. It can be empty.
    std::string text();
    bool atEnd() const { return line_.find_first_not_of(' ', position_) == std::string::npos; }

private:
    std::string line_;
    size_t position_ = 0;
};
