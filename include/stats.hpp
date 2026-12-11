#ifndef STATS_HPP
#define STATS_HPP

#include <cstdint>
#include "helpers/cacheTypes.hpp"

struct CacheLevelStats {
    uint64_t totalAccesses{}; // Total number of accesses to the cache level
    uint64_t totalHits{}; // Total number of hits in the cache level
    uint64_t totalMisses{}; // Total number of misses in the cache level
    uint64_t totalReads{}; // Total number of read accesses to the cache level
    uint64_t ReadHits{}; // Total number of read hits in the cache level
    uint64_t ReadMisses{}; // Total number of read misses in the cache level
    uint64_t totalWrites{}; // Total number of write accesses to the cache level
    uint64_t WriteHits{}; // Total number of write hits in the cache level
    uint64_t WriteMisses{}; // Total number of write misses in the cache level
    uint64_t totalEvictions{}; // Total number of evictions from the cache level
    uint64_t cleanEvictions{}; // Total number of clean evictions from the cache level
    uint64_t dirtyEvictions{}; // Total number of dirty evictions from the cache level
    
};

struct GlobalCacheStats {
    CacheLevelStats L1D; // Statistics for Level 1 cache
    CacheLevelStats L1I; // Statistics for Level 1 instruction cache
    CacheLevelStats L2; // Statistics for Level 2 cache
    CacheLevelStats L3; // Statistics for Level 3 cache
    uint64_t totalAccesses{}; // Total number of accesses across all cache levels
    uint64_t totalHits{}; // Total number of hits across all cache levels
    uint64_t totalMisses{}; // Total number of misses across all cache levels
    uint64_t ramAccessesRead{}; // Total number of read accesses to RAM
    uint64_t ramAccessesWrite{}; // Total number of write accesses to RAM

    CacheLevelStats& getCacheLevelStats(CacheLevelType type) {
        switch (type) {
            case CacheLevelType::L1D:
                return L1D;
            case CacheLevelType::L1I:
                return L1I;
            case CacheLevelType::L2:
                return L2;
            case CacheLevelType::L3:
                return L3;
            default:
                throw std::invalid_argument("Invalid cache level type");
        }
    }
};

class Stats
{
    public:
        static Stats& getInstance();
        GlobalCacheStats& getGlobalCacheStats();

        

    private:
        GlobalCacheStats cacheStats; // Global cache statistics

};




#endif // STATS_HPP