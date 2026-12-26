#include "hash_map.hpp"
#include <cstdint>
#include <utility>

// FNV-1a, 64 bits
static uint64_t hash(const std::string &key) {
    uint64_t result = 14695981039346656037ULL;
    for (unsigned char c : key) {
        result ^= c;
        result *= 1099511628211ULL;
    }
    return result;
}

size_t HashMap::bucketIndex(const std::string &key, size_t bucket_count) {
    return hash(key) % bucket_count;
}

std::optional<int> HashMap::find(const std::string &key) const {
    for (const Entry &entry : buckets_[bucketIndex(key, buckets_.size())]) {
        if (entry.key == key) return entry.value;
    }
    return std::nullopt;
}

void HashMap::insert(const std::string &key, int value) {
    if (size_ == buckets_.size()) grow();
    buckets_[bucketIndex(key, buckets_.size())].push_back({key, value});
    ++size_;
}

void HashMap::grow() {
    std::vector<Bucket> larger(buckets_.size() * 2);
    for (Bucket &bucket : buckets_) {
        for (Entry &entry : bucket) larger[bucketIndex(entry.key, larger.size())].push_back(std::move(entry));
    }
    buckets_ = std::move(larger);
}
