from simulator import Stats, GlobalCacheStats, CacheLevelStats, CacheLevelType, CacheReplacementPolicy, CacheWritePolicy
from dataclasses import dataclass


@dataclass
class CacheLevelStatsData:
    level_type: CacheLevelType
    n_sets: int
    associativity: int
    replacement_policy: CacheReplacementPolicy
    write_policy: CacheWritePolicy
    
    def __str__(self):
        return f"Level: {self.level_type.name}, Sets: {self.n_sets}, Associativity: {self.associativity}, Replacement Policy: {self.replacement_policy.name}, Write Policy: {self.write_policy.name}"

@dataclass
class CacheStats:
    global_stats: GlobalCacheStats
    l1d_info: CacheLevelStatsData
    l1i_info: CacheLevelStatsData
    l2_info: CacheLevelStatsData
    l3_info: CacheLevelStatsData
    