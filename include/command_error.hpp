#pragma once

#include <stdexcept>

// Why a command could not be carried out, in words for the user.
class CommandError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};
