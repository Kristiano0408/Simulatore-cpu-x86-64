#ifndef CACHE_POLICY_TEST_HPP
#define CACHE_POLICY_TEST_HPP
#include "../include/registerFile.hpp"
#include "../include/helpers/cacheTypes.hpp"
#include "../include/bus.hpp"
#include <vector>
#include <string>
#include "gtest/gtest.h"

struct TestCase
{
    std::string description;

    // Program loaded at address 0
    std::vector<uint8_t> program;

    // CPU initial state
    std::vector<std::pair<Register, uint64_t>> initial_regs = {};

    std::vector<std::pair<Flagbit, bool>> initial_flags = {};

    // Memory initial state
    std::vector<std::pair<uint64_t, uint8_t>> initial_mem = {};

    // Expected final CPU state
    std::vector<std::pair<Register, uint64_t>> expected_regs = {};

    // Expected final memory state
    std::vector<std::pair<uint64_t, uint8_t>> expected_mem = {};

    // Expected final CPU flags
    std::vector<std::pair<Flagbit, bool>> expected_flags = {};
};

std::string sanitizeTestName(std::string name)
{
    for (char& c : name)
    {
        if (!std::isalnum(static_cast<unsigned char>(c)))
        {
            c = '_';
        }
    }

    return name;
}

std::vector<TestCase> buildCachePolicyTests();



class CachePolicyInstructionExecutionTest : public ::testing::TestWithParam<TestCase>
{
    protected:
        Bus bus;
        void run(const WritePolicyType writePolicy);
        void checkResults();
};


#endif // CACHE_POLICY_TEST_HPP