#include "repository.hpp"
#include "command_error.hpp"

int Repository::findId(const std::string &name) const {
    const auto id = ids_.find(name);
    if (!id) throw CommandError("File '" + name + "' not found.");
    return *id;
}

void Repository::changed(int file_id) {
    by_last_change_.set(file_id, ++change_count_);
    by_versions_.set(file_id, files_[file_id].versionCount());
}

void Repository::create(const std::string &name) {
    if (ids_.find(name)) throw CommandError("File with name '" + name + "' already exists.");
    const int id = static_cast<int>(files_.size());
    files_.emplace_back(name);
    ids_.insert(name, id);
    changed(id);
}

const std::string &Repository::read(const std::string &name) const {
    return files_[findId(name)].content();
}

void Repository::append(const std::string &name, const std::string &text) {
    const int id = findId(name);
    files_[id].append(text);
    changed(id);
}

void Repository::replace(const std::string &name, const std::string &text) {
    const int id = findId(name);
    files_[id].replace(text);
    changed(id);
}

void Repository::snapshot(const std::string &name, const std::string &message) {
    const int id = findId(name);
    if (!files_[id].snapshot(message)) throw CommandError("The active version is already a Snapshot.");
    changed(id);
}

void Repository::rollback(const std::string &name) {
    File &file = files_[findId(name)];
    if (!file.activate(file.parentOfActive())) {
        throw CommandError("No previous version to rollback to for file '" + name + "'.");
    }
}

void Repository::rollback(const std::string &name, int version_id) {
    if (!files_[findId(name)].activate(version_id)) {
        throw CommandError("Version ID " + std::to_string(version_id) + " not found for file '" + name + "'.");
    }
}

std::vector<const Version *> Repository::history(const std::string &name) const {
    return files_[findId(name)].history();
}

std::vector<const File *> Repository::recentFiles(int count) const {
    return filesWithIds(by_last_change_.top(count));
}

std::vector<const File *> Repository::biggestTrees(int count) const {
    return filesWithIds(by_versions_.top(count));
}

std::vector<const File *> Repository::filesWithIds(const std::vector<int> &file_ids) const {
    std::vector<const File *> files;
    for (int id : file_ids) files.push_back(&files_[id]);
    return files;
}
