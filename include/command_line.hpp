#pragma once

#include "arguments.hpp"
#include "repository.hpp"
#include <istream>
#include <ostream>
#include <string>

// Reads commands, carries them out on a repository and prints the results.
class CommandLine {
public:
    CommandLine(std::istream &in, std::ostream &out) : in_(in), out_(out) {}

    void run();  // Until END or the end of the input

private:
    void execute(const std::string &line);

    // One function per command
    void create(Arguments &arguments);
    void read(Arguments &arguments);
    void insert(Arguments &arguments);
    void update(Arguments &arguments);
    void snapshot(Arguments &arguments);
    void rollback(Arguments &arguments);
    void history(Arguments &arguments);
    void recentFiles(Arguments &arguments);
    void biggestTrees(Arguments &arguments);

    std::istream &in_;
    std::ostream &out_;
    Repository repository_;
};
