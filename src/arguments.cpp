#include "arguments.hpp"
#include "command_error.hpp"
#include <algorithm>
#include <charconv>

static const char *const kMissing = "Invalid command or insufficient arguments.";

std::string Arguments::word() {
    if (atEnd()) throw CommandError(kMissing);
    const size_t start = line_.find_first_not_of(' ', position_);
    position_ = std::min(line_.find(' ', start), line_.size());
    return line_.substr(start, position_ - start);
}

int Arguments::number(const std::string &message) {
    const std::string digits = word();
    const char *const end = digits.data() + digits.size();
    int value = 0;
    const auto result = std::from_chars(digits.data(), end, value);
    if (result.ec != std::errc() || result.ptr != end) throw CommandError(message);
    return value;
}

std::string Arguments::text() {
    if (position_ == line_.size()) throw CommandError(kMissing);
    const size_t start = position_ + 1;
    position_ = line_.size();
    return line_.substr(start);
}
