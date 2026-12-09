#include "../include/stats.hpp"

Stats& Stats::getInstance()
{
    static Stats instance;
    return instance;
}

GlobalCacheStats& Stats::getGlobalCacheStats()
{
    return cacheStats;
}