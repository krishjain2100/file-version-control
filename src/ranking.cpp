#include "ranking.hpp"
#include <queue>

bool Ranking::isHigher(const Entry &a, const Entry &b) {
    return a.key != b.key ? a.key > b.key : a.file_id < b.file_id;
}

void Ranking::place(size_t position, const Entry &entry) {
    heap_[position] = entry;
    positions_[entry.file_id] = position;
}

void Ranking::set(int file_id, long long key) {
    if (file_id == static_cast<int>(positions_.size())) {
        positions_.push_back(heap_.size());
        heap_.push_back({key, file_id});
    }
    const Entry entry{key, file_id};
    size_t position = positions_[file_id];
    while (position > 0) {
        const size_t parent = (position - 1) / 2;
        if (!isHigher(entry, heap_[parent])) break;
        place(position, heap_[parent]);
        position = parent;
    }
    place(position, entry);
}

// The next highest entry is always a child of one that was already taken, so only those are compared.
std::vector<int> Ranking::top(int count) const {
    const auto is_lower = [this](size_t a, size_t b) { return isHigher(heap_[b], heap_[a]); };
    std::priority_queue<size_t, std::vector<size_t>, decltype(is_lower)> candidates(is_lower);
    if (!heap_.empty()) candidates.push(0);

    std::vector<int> file_ids;
    while (static_cast<int>(file_ids.size()) < count && !candidates.empty()) {
        const size_t position = candidates.top();
        candidates.pop();
        file_ids.push_back(heap_[position].file_id);
        for (size_t child = 2 * position + 1; child <= 2 * position + 2; ++child) {
            if (child < heap_.size()) candidates.push(child);
        }
    }
    return file_ids;
}
