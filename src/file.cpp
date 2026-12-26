#include "file.hpp"
#include <utility>

File::File(std::string name) : name_(std::move(name)) {
    versions_.push_back({0, kNoParent, ""});
    snapshot("Initial Snapshot");
}

void File::append(const std::string &text) {
    editableVersion().content += text;
}

void File::replace(const std::string &text) {
    editableVersion().content = text;
}

Version &File::editableVersion() {
    if (active().is_snapshot) {
        Version next{versionCount(), active_id_, active().content};
        active_id_ = next.id;
        versions_.push_back(std::move(next));
    }
    return versions_[active_id_];
}

bool File::snapshot(const std::string &message) {
    Version &version = versions_[active_id_];
    if (version.is_snapshot) return false;
    version.is_snapshot = true;
    version.message = message;
    version.snapshot_time = std::time(nullptr);
    return true;
}

bool File::activate(int version_id) {
    if (version_id < 0 || version_id >= versionCount()) return false;
    active_id_ = version_id;
    return true;
}

std::vector<const Version *> File::history() const {
    std::vector<const Version *> snapshots;
    for (int id = active_id_; id != kNoParent; id = versions_[id].parent_id) {
        if (versions_[id].is_snapshot) snapshots.push_back(&versions_[id]);
    }
    return snapshots;
}
