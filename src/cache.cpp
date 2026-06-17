#include "cache.hpp"

double CacheStats::hit_rate() const {
    return accesses == 0 ? 0.0 : static_cast<double>(hits) / static_cast<double>(accesses);
}

DirectMappedCache::DirectMappedCache(std::size_t lines, std::size_t line_bytes)
    : lines_(lines), line_bytes_(line_bytes), table_(lines) {}

bool DirectMappedCache::access(std::uint32_t address) {
    const std::uint32_t block = address / static_cast<std::uint32_t>(line_bytes_);
    const std::uint32_t index = block % static_cast<std::uint32_t>(lines_);
    const std::uint32_t tag = block / static_cast<std::uint32_t>(lines_);

    stats_.accesses++;
    Line &line = table_[index];
    if (line.valid && line.tag == tag) {
        stats_.hits++;
        return true;
    }

    stats_.misses++;
    line.valid = true;
    line.tag = tag;
    return false;
}

const CacheStats &DirectMappedCache::stats() const {
    return stats_;
}

