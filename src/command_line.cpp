#include "command_line.hpp"
#include "command_error.hpp"
#include <iomanip>
#include <unordered_map>

void CommandLine::run() {
    std::string line;
    while (out_ << "> " && std::getline(in_, line) && line != "END") {
        if (line.empty()) continue;
        try {
            execute(line);
        } catch (const CommandError &error) {
            out_ << "Error: " << error.what() << "\n";
        }
    }
}

void CommandLine::execute(const std::string &line) {
    using Handler = void (CommandLine::*)(Arguments &);
    static const std::unordered_map<std::string, Handler> kHandlers = {
        {"CREATE", &CommandLine::create},
        {"READ", &CommandLine::read},
        {"INSERT", &CommandLine::insert},
        {"UPDATE", &CommandLine::update},
        {"SNAPSHOT", &CommandLine::snapshot},
        {"ROLLBACK", &CommandLine::rollback},
        {"HISTORY", &CommandLine::history},
        {"RECENT_FILES", &CommandLine::recentFiles},
        {"BIGGEST_TREES", &CommandLine::biggestTrees},
    };
    Arguments arguments(line);
    const auto handler = kHandlers.find(arguments.word());
    if (handler == kHandlers.end()) throw CommandError("Invalid command or insufficient arguments.");
    (this->*handler->second)(arguments);
}

void CommandLine::create(Arguments &arguments) {
    const std::string name = arguments.word();
    repository_.create(name);
    out_ << "Success: File '" << name << "' was created.\n";
}

void CommandLine::read(Arguments &arguments) {
    const std::string name = arguments.word();
    const std::string &content = repository_.read(name);
    out_ << "--- Reading file '" << name << "' ---\n" << content << "\n";
}

void CommandLine::insert(Arguments &arguments) {
    const std::string name = arguments.word();
    repository_.append(name, arguments.text());
    out_ << "Success: Appended content to file '" << name << "'.\n";
}

void CommandLine::update(Arguments &arguments) {
    const std::string name = arguments.word();
    repository_.replace(name, arguments.text());
    out_ << "Success: File '" << name << "' was updated.\n";
}

void CommandLine::snapshot(Arguments &arguments) {
    const std::string name = arguments.word();
    const std::string message = arguments.text();
    repository_.snapshot(name, message);
    out_ << "Success: Snapshot created for file '" << name << "' with message: '" << message << "'.\n";
}

void CommandLine::rollback(Arguments &arguments) {
    const std::string name = arguments.word();
    if (arguments.atEnd()) {
        repository_.rollback(name);
        out_ << "Success: Rolled back to previous version for file '" << name << "'.\n";
        return;
    }
    const int version_id = arguments.number("Invalid Version ID format.");
    repository_.rollback(name, version_id);
    out_ << "Success: Rolled back file '" << name << "' to version ID " << version_id << ".\n";
}

void CommandLine::history(Arguments &arguments) {
    const std::string name = arguments.word();
    const std::vector<const Version *> snapshots = repository_.history(name);
    out_ << "--- History for file: " << name << " ---\n";
    for (const Version *version : snapshots) {
        out_ << "ID: " << version->id
             << ", Snapshot Timestamp: " << std::put_time(std::localtime(&version->snapshot_time), "%Y-%m-%d %H:%M:%S")
             << ", Message: " << version->message << "\n";
    }
}

// Reads how many files to list
static int fileCount(Arguments &arguments) {
    const int count = arguments.number("Number of files must be a whole number.");
    if (count <= 0) throw CommandError("Number of files must be positive.");
    return count;
}

static void printIfFewer(std::ostream &out, size_t listed, int requested) {
    if (listed < static_cast<size_t>(requested)) out << "There are less than " << requested << " files\n";
}

void CommandLine::recentFiles(Arguments &arguments) {
    const int count = fileCount(arguments);
    const std::vector<const File *> files = repository_.recentFiles(count);
    out_ << "--- Most Recently Modified Files ---\n";
    for (const File *file : files) out_ << "Name: " << file->name() << "\n";
    printIfFewer(out_, files.size(), count);
}

void CommandLine::biggestTrees(Arguments &arguments) {
    const int count = fileCount(arguments);
    const std::vector<const File *> files = repository_.biggestTrees(count);
    out_ << "--- Files with largest version count ---\n";
    for (const File *file : files) {
        out_ << "Name: " << file->name() << ", Total Versions: " << file->versionCount() << "\n";
    }
    printIfFewer(out_, files.size(), count);
}
