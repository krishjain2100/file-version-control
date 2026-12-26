#pragma once

#include <optional>
#include <string>
#include <vector>

// Maps names to IDs, with separate chaining. The table doubles when it is full, so lookups stay
// O(1) on average.
class HashMap {
public:
    HashMap() : buckets_(kInitialBuckets) {}

    std::optional<int> find(const std::string &key) const;
    void insert(const std::string &key, int value);  // The key must be new

private:
    struct Entry {
        std::string key;
        int value;
    };
    using Bucket = std::vector<Entry>;

    static constexpr size_t kInitialBuckets = 64;

    static size_t bucketIndex(const std::string &key, size_t bucket_count);
    void grow();

    std::vector<Bucket> buckets_;
    size_t size_ = 0;
};
