#pragma once

#include <vector>

// Ranks files by a number that only goes up, such as their version count. It is a max-heap that
// also knows where each file is, so it can move a file up in O(log n); std::priority_queue cannot.
class Ranking {
public:
    // Adds the file or raises its key. IDs are given out in order: 0, 1, 2...
    void set(int file_id, long long key);
    // The IDs of the highest files, highest first, and older files first among equals.
    // Takes O(count log count), however many files there are.
    std::vector<int> top(int count) const;

private:
    struct Entry {
        long long key;
        int file_id;
    };

    static bool isHigher(const Entry &a, const Entry &b);
    void place(size_t position, const Entry &entry);

    std::vector<Entry> heap_;
    std::vector<size_t> positions_;  // Of each file in heap_
};
