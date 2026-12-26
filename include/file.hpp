#pragma once

#include <ctime>
#include <string>
#include <vector>

// A node in a file's version tree. A snapshot can no longer change.
struct Version {
    int id;
    int parent_id;  // File::kNoParent for the first version
    std::string content;
    bool is_snapshot = false;
    std::string message = "";       // Only for snapshots
    std::time_t snapshot_time = 0;  // Only for snapshots
};

// A file and its version tree. One version is active: it is the one that is read and edited.
class File {
public:
    static constexpr int kNoParent = -1;

    explicit File(std::string name);

    const std::string &name() const { return name_; }
    const std::string &content() const { return active().content; }
    int versionCount() const { return static_cast<int>(versions_.size()); }

    // If the active version is a snapshot, these start a new version below it.
    void append(const std::string &text);
    void replace(const std::string &text);

    // Both return false and change nothing if they cannot be done.
    bool snapshot(const std::string &message);  // The active version must not be a snapshot yet
    bool activate(int version_id);
    int parentOfActive() const { return active().parent_id; }

    // The snapshots from the active version back to the first one.
    std::vector<const Version *> history() const;

private:
    const Version &active() const { return versions_[active_id_]; }
    Version &editableVersion();

    std::string name_;
    std::vector<Version> versions_;  // Indexed by ID
    int active_id_ = 0;
};
