#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

struct CacheStats {
    std::uint64_t accesses = 0;
    std::uint64_t hits = 0;
    std::uint64_t misses = 0;

    double hit_rate() const;
};

class DirectMappedCache {
public:
    DirectMappedCache(std::size_t lines, std::size_t line_bytes);
    bool access(std::uint32_t address);
    const CacheStats &stats() const;

private:
    struct Line {
        bool valid = false;
        std::uint32_t tag = 0;
    };

    std::size_t lines_;
    std::size_t line_bytes_;
    std::vector<Line> table_;
    CacheStats stats_;
};

