#pragma once

#include "file.hpp"
#include "hash_map.hpp"
#include "ranking.hpp"
#include <string>
#include <vector>

// All the files, found by name and ranked by last change and by number of versions.
// Functions that cannot do what they are asked throw a CommandError and change nothing.
class Repository {
public:
    void create(const std::string &name);
    const std::string &read(const std::string &name) const;
    void append(const std::string &name, const std::string &text);
    void replace(const std::string &name, const std::string &text);
    void snapshot(const std::string &name, const std::string &message);
    void rollback(const std::string &name);  // To the parent of the active version
    void rollback(const std::string &name, int version_id);
    std::vector<const Version *> history(const std::string &name) const;

    std::vector<const File *> recentFiles(int count) const;
    std::vector<const File *> biggestTrees(int count) const;

private:
    int findId(const std::string &name) const;
    void changed(int file_id);  // Updates the rankings
    std::vector<const File *> filesWithIds(const std::vector<int> &file_ids) const;

    std::vector<File> files_;  // Indexed by ID, in the order they were created
    HashMap ids_;              // From file names
    Ranking by_last_change_;
    Ranking by_versions_;
    long long change_count_ = 0;
};
