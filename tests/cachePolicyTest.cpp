#include "cachePolicyTest.hpp"
#include "gtest/gtest.h"

using std::hex;

void CachePolicyInstructionExecutionTest::run(WritePolicyType policy)
{
    const auto& test = GetParam();
    

        bus.getCPU().cpuReset();
        bus.getCPU().getCacheManager().getL1DCache().setWritePolicy(policy);
        bus.getCPU().getCacheManager().getL2Cache().setWritePolicy(policy);
        bus.getCPU().getCacheManager().getL3Cache().setWritePolicy(policy);
   
        bus.getMemory().setDataPartial(test.program, 0x0000);

        // -------------------------------------------------------------------------
        // Initialize registers
        // -------------------------------------------------------------------------

        for (const auto& [reg, value] : test.initial_regs)
        {
            bus.getCPU().getRegisters().getReg(reg).raw() = value;
        }

        for (const auto& [flag, value] : test.initial_flags)
        {
            bus.getCPU().getRegisters().getFlags().setFlag(flag, value);
        }

        // -------------------------------------------------------------------------
        // Initialize data memory
        // -------------------------------------------------------------------------

        for (const auto& [addr, value] : test.initial_mem)
        {
            bus.getMemory().writeTest(addr, value);
        }

       

        // -------------------------------------------------------------------------
        // Run CPU
        // -------------------------------------------------------------------------
        // We intentionally give the CPU enough cycles for:
        //
        //   pipeline
        //   cache lookup
        //   L1 miss
        //   L2 miss
        //   L3 miss
        //   RAM access
        //   cache line fills
        //   eventual write-back
        //
        // This is a functional test, not a performance benchmark.
        //

        constexpr size_t MAX_CYCLES = 100;

        for (size_t c = 0; c < MAX_CYCLES; ++c)
        {
            DEBUG_LOG(debugLog("Cycle " + std::to_string(c)));
            bus.tick();
        }

        bus.getCPU().getCacheManager().flushAllCaches();


}



void CachePolicyInstructionExecutionTest::checkResults()
{
    const auto& test = GetParam();
    // -------------------------------------------------------------------------
    // Registers
    // -------------------------------------------------------------------------

    for (const auto& [reg, expected] : test.expected_regs)
    {
        const uint64_t got =
            bus.getCPU().getRegisters().getReg(reg).raw();

        EXPECT_EQ(got,expected)<< "Register " << toStringRegister(reg) << " expected: " << hex << expected << ", got: " << hex << got;
    }

    // -------------------------------------------------------------------------
    // Memory
    // -------------------------------------------------------------------------

    for (const auto& [addr, expected] : test.expected_mem)
    {
        const uint8_t got =
            bus.getMemory().readTest(addr);

        EXPECT_EQ(got, expected) << "Memory at address " << hex << addr << " expected: " << hex << expected << ", got: " << hex << got;
    }

    // -------------------------------------------------------------------------
    // Flags
    // -------------------------------------------------------------------------

    for (const auto& [flag, expected] : test.expected_flags)
    {
        const bool got =
            bus.getCPU().getRegisters().getFlags().getFlag(flag);

        EXPECT_EQ(got, expected) << "Flag " << toStringFlag(flag) << " expected: " << expected << ", got: " << got;
    }

}




TEST_P(CachePolicyInstructionExecutionTest, Instruction_Correct_Execution_WriteThroughAllocate)
{
    run(WritePolicyType::WRITE_THROUGH_ALLOCATE);
    checkResults();

}

TEST_P(CachePolicyInstructionExecutionTest, Instruction_Correct_Execution_WriteBackAllocate)
{
    run(WritePolicyType::WRITE_BACK_ALLOCATE);
    checkResults();
}

TEST_P(CachePolicyInstructionExecutionTest, Instruction_Correct_Execution_WriteThroughNoAllocate)
{
    run(WritePolicyType::WRITE_THROUGH_NO_ALLOCATE);
    checkResults();
}

TEST_P(CachePolicyInstructionExecutionTest, Instruction_Correct_Execution_WriteBackNoAllocate)
{
    run(WritePolicyType::WRITE_BACK_NO_ALLOCATE);
    checkResults();
}




INSTANTIATE_TEST_SUITE_P(Instruction_Correct_Execution_Test, CachePolicyInstructionExecutionTest, ::testing::ValuesIn(buildCachePolicyTests()),
                         [](const ::testing::TestParamInfo<TestCase>& paramInfo)
                         {
                             // The TestCase_<index> prefix guarantees uniqueness even
                             // when two descriptions collapse to the same sanitized name.
                             return "TestCase_" + std::to_string(paramInfo.index) + "_" +
                                    sanitizeTestName(paramInfo.param.description);
                         });
    


std::vector<TestCase> buildCachePolicyTests()
{
    std::vector<TestCase> tests{};

    tests.push_back({
        .description = "MOV RAX, RBX; MOV RCX, [RAX + RBX] with hazard on address calculation;",
        .program = {
            0x48, 0x89, 0xD8,       // MOV RAX, RBX
            0x48, 0x8B, 0x0C, 0x18, // MOV RCX, [RAX + RBX]
        },
        .initial_regs = {
            {Register::RAX, 0x2000},
            {Register::RBX, 0x100},
        },
        .initial_flags = {},
        .initial_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
            {0X2100, 0X11},
            {0X2101, 0X22},
            {0X2102, 0X33},
            {0X2103, 0X44},
            {0X2104, 0X55},
            {0X2105, 0X66},
            {0X2106, 0X77},
            {0X2107, 0X88}
        },
        .expected_regs = {
            {Register::RAX, 0x100},
            {Register::RBX, 0x100},
            {Register::RCX, 0xFFFFFFFFFFFFFFFF},
        },
        .expected_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
            {0X2100, 0X11},
            {0X2101, 0X22},
            {0X2102, 0X33},
            {0X2103, 0X44},
            {0X2104, 0X55},
            {0X2105, 0X66},
            {0X2106, 0X77},
            {0X2107, 0X88}
        },
        .expected_flags = {}
    });

    tests.push_back({
        .description = "MOV RAX, RBX; MOV RCX, [RAX + RBX] with hazard on address calculation; MOV DL, 1",
        .program = {
            0x48, 0x89, 0xD8,       // MOV RAX, RBX
            0x48, 0x8B, 0x0C, 0x18, // MOV RCX, [RAX + RBX]
            0xB2, 0x01,             // MOV DL, 1
        },
        .initial_regs = {
            {Register::RAX, 0x2000},
            {Register::RBX, 0x100},
        },
        .initial_flags = {},
        .initial_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
            {0X2100, 0X11},
            {0X2101, 0X22},
            {0X2102, 0X33},
            {0X2103, 0X44},
            {0X2104, 0X55},
            {0X2105, 0X66},
            {0X2106, 0X77},
            {0X2107, 0X88}
        },
        .expected_regs = {
            {Register::RAX, 0x100},
            {Register::RBX, 0x100},
            {Register::RCX, 0xFFFFFFFFFFFFFFFF},
            {Register::RDX, 0x1},
        },
        .expected_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
            {0X2100, 0X11},
            {0X2101, 0X22},
            {0X2102, 0X33},
            {0X2103, 0X44},
            {0X2104, 0X55},
            {0X2105, 0X66},
            {0X2106, 0X77},
            {0X2107, 0X88}
        },
        .expected_flags = {}
    });
    
    tests.push_back({
        .description = "MOV RAX, RBX; MOV RCX, [RAX + RBX] with hazard on address calculation; MOV RAX, RCX",
        .program = {
            0x48, 0x89, 0xD8,       // MOV RAX, RBX
            0x48, 0x8B, 0x0C, 0x18, // MOV RCX, [RAX + RBX]
            0x48, 0x89, 0xC8,       // MOV RAX, RCX
        },
        .initial_regs = {
            {Register::RAX, 0x2000},
            {Register::RBX, 0x100},
        },
        .initial_flags = {},
        .initial_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
            {0X2100, 0X11},
            {0X2101, 0X22},
            {0X2102, 0X33},
            {0X2103, 0X44},
            {0X2104, 0X55},
            {0X2105, 0X66},
            {0X2106, 0X77},
            {0X2107, 0X88}
        },
        .expected_regs = {
            {Register::RAX, 0xFFFFFFFFFFFFFFFF},
            {Register::RBX, 0x100},
            {Register::RCX, 0xFFFFFFFFFFFFFFFF},
        },
        .expected_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
            {0X2100, 0X11},
            {0X2101, 0X22},
            {0X2102, 0X33},
            {0X2103, 0X44},
            {0X2104, 0X55},
            {0X2105, 0X66},
            {0X2106, 0X77},
            {0X2107, 0X88}
        },
        .expected_flags = {}
    });


    tests.push_back({
        .description = "MOV RAX, RBX; MOV RCX, [RAX + RBX] with hazard on address calculation; MOV RAX, RCX; MOV DL, 1",
        .program = {
            0x48, 0x89, 0xD8,       // MOV RAX, RBX
            0x48, 0x8B, 0x0C, 0x18, // MOV RCX, [RAX + RBX]
            0x48, 0x89, 0xC8,       // MOV RAX, RCX
            0xB2, 0x01,             // MOV DL, 1
        },
        .initial_regs = {
            {Register::RAX, 0x2000},
            {Register::RBX, 0x100},
        },
        .initial_flags = {},
        .initial_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
            {0X2100, 0X11},
            {0X2101, 0X22},
            {0X2102, 0X33},
            {0X2103, 0X44},
            {0X2104, 0X55},
            {0X2105, 0X66},
            {0X2106, 0X77},
            {0X2107, 0X88}
        },
        .expected_regs = {
            {Register::RAX, 0xFFFFFFFFFFFFFFFF},
            {Register::RBX, 0x100},
            {Register::RCX, 0xFFFFFFFFFFFFFFFF},
            {Register::RDX, 0x1},
        },
        .expected_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
            {0X2100, 0X11},
            {0X2101, 0X22},
            {0X2102, 0X33},
            {0X2103, 0X44},
            {0X2104, 0X55},
            {0X2105, 0X66},
            {0X2106, 0X77},
            {0X2107, 0X88}
        },
        .expected_flags = {}
    });

    tests.push_back({
        .description = "MOV [RAX + RBX], RCX; MOV RDX, [RAX + RBX] with hazard on address calculation; MOV AL, 1",
        .program = {
            0x48, 0x89, 0x0C, 0x18, // MOV [RAX + RBX], RCX
            0x48, 0x8B, 0x14, 0x18, // MOV RDX, [RAX + RBX]
            0x04, 0x01,             // MOV AL, 1
        },
        .initial_regs = {
            {Register::RAX, 0x200},
            {Register::RBX, 0x100},
            {Register::RCX, 0xFFFFFFFFFFFFFFFF},
        },
        .initial_flags = {},
        .initial_mem = {
            {0X0300, 0X00},
            {0X0301, 0X00},
            {0X0302, 0X00},
            {0X0303, 0X00},
            {0X0304, 0X00},
            {0X0305, 0X00},
            {0X0306, 0X00},
            {0X0307, 0X00},
         
        },
        .expected_regs = {
            {Register::RAX, 0x201},
            {Register::RBX, 0x100},
            {Register::RCX, 0xFFFFFFFFFFFFFFFF},
            {Register::RDX, 0xFFFFFFFFFFFFFFFF},
        },
        .expected_mem = {
            {0X0300, 0XFF},
            {0X0301, 0XFF},
            {0X0302, 0XFF},
            {0X0303, 0XFF},
            {0X0304, 0XFF},
            {0X0305, 0XFF},
            {0X0306, 0XFF},
            {0X0307, 0XFF},
        },
        .expected_flags = {}
    });


    tests.push_back({
        .description = "MOV RAX,RBX; MOV RCX,[RAX+RBX]; ADD RDX,RCX; ADC RSI,RDI; address hazard plus flag hazard",
        .program = {
            0x48, 0x89, 0xD8,       // MOV RAX, RBX       -> RAX = 0x100
            0x48, 0x8B, 0x0C, 0x18, // MOV RCX, [RAX+RBX] -> reads 0x200 = 0xFF...FF
            0x48, 0x01, 0xCA,       // ADD RDX, RCX       -> 1 + 0xFF...FF wraps, CF=1
            0x48, 0x11, 0xFE        // ADC RSI, RDI       -> 5 + 7 + CF(1) = 0xD, CF=0
        },
        .initial_regs = {
            {Register::RAX, 0x2000},
            {Register::RBX, 0x100},
            {Register::RDX, 0x1},
            {Register::RSI, 0x5},
            {Register::RDI, 0x7},
        },
        .initial_flags = {
            {Flagbit::CF, false}
        },
        .initial_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
        },
        .expected_regs = {
            {Register::RAX, 0x100},
            {Register::RBX, 0x100},
            {Register::RCX, 0xFFFFFFFFFFFFFFFF},
            {Register::RDX, 0x0},
            {Register::RSI, 0xD},  // carry produced after the load must reach the ADC
            {Register::RDI, 0x7},
        },
        .expected_mem = {
            {0X0200, 0Xff},
            {0X0201, 0Xff},
            {0X0202, 0Xff},
            {0X0203, 0Xff},
            {0X0204, 0Xff},
            {0X0205, 0Xff},
            {0X0206, 0Xff},
            {0X0207, 0Xff},
        },
        // flags after the final ADC RSI, RDI (5 + 7 + CF(1) = 13)
        .expected_flags = {
            {Flagbit::CF, false},  // 5 + 7 + 1 = 13, no carry out of 64 bits
            {Flagbit::PF, false},  // 0x0D: 0b1101 -> 3 set bits -> odd parity
            {Flagbit::AF, false},  // 0x5 + 0x7 + 1 = 0xD, no carry out of bit 3
            {Flagbit::ZF, false},
            {Flagbit::SF, false},
            {Flagbit::OF, false}
        }
    });

   
    return tests;
}