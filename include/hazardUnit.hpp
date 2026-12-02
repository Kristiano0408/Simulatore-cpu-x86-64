#ifndef HAZARDUNIT_HPP
#define HAZARDUNIT_HPP

#include "pipelineController.hpp"
#include "pipeline.hpp"
#include "device.hpp"
#include "instruction.hpp"
#include "helpers/operandTypes.hpp"
#include <bitset>
#include <variant>

struct StageStatusInfo
{
    StageStatus status;
    bool bufferStalled;
};

enum class OperandRole : uint8_t
{
    SRC = 0,
    DEST = 1,
    AUX = 2,
    RSP = 3, // Special role for RSP register, used for push/pop instructions
    RIP = 4, // Used only for writing the next instruction address to RIP register and for initialising PC
    COUNT = 5

};



struct OperandInfo
{
    struct MemoryReference 
    {
        uint64_t address{};
        uint64_t accessLenght{};
    };

    OperandRole role{OperandRole::COUNT};
    OperandType type{OperandType::NONE};
    bool needRead{false};
    bool needWrite{false};
    
    std::variant<Register, MemoryReference> operandRef { Register::DummyRegister }; // Use std::variant to hold either a Register or MemoryReference
   
};

constexpr size_t FLAG_COUNT = 12; //least significant 12 bits of RFLAGS register are used for flags, the rest are reserved

using FlagsMask = std::bitset<FLAG_COUNT>;

struct InstructionFlagsInfo
{
    FlagsMask flagsNeeded{};
    FlagsMask flagsAffected{};
};

struct DecodedRegistersInfo
{
    Register rmReg{Register::DummyRegister}; //register used in the instruction (if any)
    Register regReg{Register::DummyRegister}; //register used in the instruction (if any)
    Register indexReg{Register::DummyRegister}; //register used in the instruction (if any)
    Register baseReg{Register::DummyRegister}; //register used in the instruction (if any)

    DecodedRegistersInfo() : rmReg(Register::DummyRegister), regReg(Register::DummyRegister), indexReg(Register::DummyRegister), 
                             baseReg(Register::DummyRegister) {};

    DecodedRegistersInfo(Register rm, Register reg, Register index, Register base) : rmReg(rm), regReg(reg), indexReg(index), 
                             baseReg(base) {};

                            

};

struct StageInstructionInfo
{
    uint64_t instructionID;
    std::array<OperandInfo, static_cast<size_t>(OperandRole::COUNT)> operands;
    InstructionFlagsInfo flagsInfo;
    DecodedRegistersInfo decodedRegisters;
    TypeofInstruction typeofInstruction{TypeofInstruction::COUNT};
    bool hasSIB;
    bool rmRegUsedForAddress;
    

};

struct PipelineStageStatus
{
    StageStatusInfo stageStatusinfo;
    StageInstructionInfo instructionInfo;
    
    

};

struct StalledStagesInfo
{
    std::array<bool, static_cast<size_t>(StageType::COUNT)> stageStalled;
    uint64_t instructionId;
};



class HazardUnit : public TickedDevice, public FaultDevice
{
    using CallBakcInflightInstructionInfo = const InstructionInFlightInfo& (*)(void* ctx);
    using CallBakcInflightInstructionInfoSet = void(*)(void* ctx);


    public:
        HazardUnit(Pipeline& pipelineRef);
        ~HazardUnit();
        void execute_operation() override; // Override the execute_operation function to handle hazard detection and resolution
        PipelineController& getPipelineController() {return pipelineController;} // Function to get the PipelineController instance
        Pipeline& getPipeline() {return pipeline;} // Function to get the Pipeline instance

        inline PipelineEventHandler* getEventHandler() { return &eventHandler; }

        void setInflightInstructionInfoCallbackCtx(void* context) { inflightInstructionInfoCtx = context; }
        void* getInflightInstructionInfoCallbackCtx() { return inflightInstructionInfoCtx;}

        void setInflightInstructionInfoCallback(CallBakcInflightInstructionInfo callback) { inflightInstructionInfoCallback = callback; }
        CallBakcInflightInstructionInfo getInflightInstructionInfoCallback() const { return inflightInstructionInfoCallback; }

        void setInflightInstructionInfoCallbackSet(CallBakcInflightInstructionInfoSet callback) { inflightInstructionInfoCallbackSet = callback; }
        CallBakcInflightInstructionInfoSet getInflightInstructionInfoCallbackSet() const { return inflightInstructionInfoCallbackSet; }

        void setHazardUnitEventHandler(HazardUnitEventHandler* hazardEventHandler) {eventHandlerForHazardsCallbacks = hazardEventHandler;}
        HazardUnitEventHandler* getHazardUnitEventHandler() const { return eventHandlerForHazardsCallbacks;}
        
        std::array<PipelineStageStatus, static_cast<size_t>(StageType::COUNT)>& getSTageInstructionsInfo() { return stageInstructionsInfo; } // Function to get the array of PipelineStageStatus for each stage
        PipelineStageStatus& getStageInstructionInfo(uint8_t stage) { return stageInstructionsInfo[static_cast<size_t>(stage)]; } // Function to get the PipelineStageStatus for a specific stage
        void setupEvents();

        static void onFetchCompleteWrapper(void* context);
        static void onDecodeCompleteWrapper(void* context);
        static void onOperandFetchCompleteWrapper(void* context);
        static void onExecuteCompleteWrapper(void* context);
        static void onMemoryStageCompleteWrapper(void* context);
        static void onWriteBackCompleteWrapper(void* context);

        static void onWaitingMemoryWrapperMemoryStage(void* context);
        static void onWaitingMemoryWrapperExecute(void* context);
        static void onWaitingMemoryWrapperFetch(void* context);

        static void onMemoryDoneWrapperFetch(void* context);
        static void onMemoryDoneWrapperExecute(void* context);
        static void onMemoryDoneWrapperMemoryStage(void* context);


    private:
        CallBakcInflightInstructionInfoSet inflightInstructionInfoCallbackSet;
        CallBakcInflightInstructionInfo inflightInstructionInfoCallback; // Callback function to get the information about the instruction currently in flight
        void* inflightInstructionInfoCtx; // Context pointer for the inflight instruction info callback
        HazardUnitEventHandler* eventHandlerForHazardsCallbacks;
        Pipeline& pipeline; // Reference to the pipeline to access its stages and buffers
        PipelineController pipelineController; // Pipeline controller to manage the pipeline stages and buffers
        PipelineEventHandler eventHandler;
        std::array<PipelineStageStatus, static_cast<size_t>(StageType::COUNT)> stageInstructionsInfo; // Array to store instruction information for each pipeline stage
        ankerl::unordered_dense::map<uint64_t, std::bitset<static_cast<size_t>(StageType::COUNT)>> stageStalledForWriteBack;
        ankerl::unordered_dense::map<uint64_t, std::bitset<static_cast<size_t>(StageType::COUNT)>>stageStalledForMemory;
        std::array<FixedSizeQueueCacheFriendly<uint64_t,static_cast<size_t>(StageType::COUNT)>, static_cast<size_t>(StageType::COUNT)> blockingInstructions; // Array of queues to store instruction IDs that are blocking each stage


        void updateFetchStageStatus();
        void updateDecodeStageStatus();
        void updateOperandFetchStageStatus();
        void updateExecuteStageStatus();
        void updateMemoryStageStatus();

        void unstalledStages();
        void clearBuffersStalledForWriteBack(uint64_t instructionId); // Function to clear the buffers that are stalled for write back for a specific instruction ID
        void clearBuffersStalledForMemory(uint64_t instructionId); // Function to clear the buffers that are stalled for memory for a specific instruction ID
        
        void manageAdressCalculationHazards(); // Function to manage address calculation hazards based on the updated stage statuses
        void manageRegisterHazards(); // Function to manage register hazards based on the updated stage statuses
        void manageMemoryHazards(); // Function to manage memory hazards based on the updated stage statuses
    
        void updateFlagsNeededForJcc(FlagsMask& flagsNeeded, uint32_t opcode); // Function to update the flags needed for a Jcc instruction based on its opcode
        void updateInstructionOperands(Instruction* instr,std::array<OperandInfo, static_cast<size_t>(OperandRole::COUNT)>& operands);

        void flushPipeline(uint64_t instructionId); // Function to flush the pipeline starting from a specific instruction ID
        void flushQueueForStage(StageType stage); // Function to flush the queue for a specific stage
        void eraseMapAboveID(uint64_t instrcutionID);
};


inline FlagsMask flagNeeded(TypeofInstruction instruction)
{
   switch (instruction)
    {
        case TypeofInstruction::MOV:
        case TypeofInstruction::ADD:
        case TypeofInstruction::SUB:
        case TypeofInstruction::LEA:
        case TypeofInstruction::INC:
        case TypeofInstruction::DEC:
        case TypeofInstruction::NEG:
        case TypeofInstruction::CMP:
        case TypeofInstruction::MUL:
        case TypeofInstruction::IMUL:
        case TypeofInstruction::DIV:
        case TypeofInstruction::IDIV:
        case TypeofInstruction::MOVZX:
        case TypeofInstruction::MOVSX:
        case TypeofInstruction::MOVSXD:
        case TypeofInstruction::PUSH:
        case TypeofInstruction::POP:
        case TypeofInstruction::AND:
        case TypeofInstruction::OR:
        case TypeofInstruction::XOR:
        case TypeofInstruction::NOT:
        case TypeofInstruction::TEST:
        case TypeofInstruction::SALSHL:
        case TypeofInstruction::SAR:
        case TypeofInstruction::SHR:
        case TypeofInstruction::ROL:
        case TypeofInstruction::ROR:
        case TypeofInstruction::JMP:
        case TypeofInstruction::CALL:
        case TypeofInstruction::RET:
            return FlagsMask();
        case TypeofInstruction::ADC:
        case TypeofInstruction::SBB:
        case TypeofInstruction::RCL:
        case TypeofInstruction::RCR:
            return FlagsMask().set(static_cast<size_t>(Flagbit::CF));
        case TypeofInstruction::Jcc: {
            return FlagsMask().set(static_cast<size_t>(Flagbit::CF))
                              .set(static_cast<size_t>(Flagbit::ZF))
                              .set(static_cast<size_t>(Flagbit::SF))
                              .set(static_cast<size_t>(Flagbit::OF))
                              .set(static_cast<size_t>(Flagbit::PF)); //all set to needed (the real check will be done in the hazard unit, we need to know if any of these flags are needed for the instruction)
        }
        default:
            return FlagsMask(); // No flags needed for other instructions
    }
}

inline FlagsMask flagAffected(TypeofInstruction instruction)
{
    switch (instruction)
    {
    case TypeofInstruction::MOV:
    case TypeofInstruction::LEA:
    case TypeofInstruction::DIV:
    case TypeofInstruction::IDIV:
    case TypeofInstruction::MOVZX:
    case TypeofInstruction::MOVSX:
    case TypeofInstruction::MOVSXD:
    case TypeofInstruction::PUSH:
    case TypeofInstruction::POP:
    case TypeofInstruction::NOT:
    case TypeofInstruction::CALL:
    case TypeofInstruction::RET:
    case TypeofInstruction::JMP:
    case TypeofInstruction::Jcc:
        return FlagsMask(); // No flags affected for MOV and LEA
    case TypeofInstruction::ADD:
    case TypeofInstruction::SUB:
    case TypeofInstruction::ADC:
    case TypeofInstruction::SBB:
    case TypeofInstruction::NEG:
    case TypeofInstruction::CMP:
        return FlagsMask().set(static_cast<size_t>(Flagbit::CF))
                          .set(static_cast<size_t>(Flagbit::PF))
                          .set(static_cast<size_t>(Flagbit::AF))
                          .set(static_cast<size_t>(Flagbit::ZF))
                          .set(static_cast<size_t>(Flagbit::SF))
                          .set(static_cast<size_t>(Flagbit::OF));
    case TypeofInstruction::INC:
    case TypeofInstruction::DEC:
        return FlagsMask().set(static_cast<size_t>(Flagbit::PF))
                          .set(static_cast<size_t>(Flagbit::AF))
                          .set(static_cast<size_t>(Flagbit::ZF))
                          .set(static_cast<size_t>(Flagbit::SF))
                          .set(static_cast<size_t>(Flagbit::OF));

    case TypeofInstruction::MUL:
    case TypeofInstruction::IMUL:
    case TypeofInstruction::RCL:
    case TypeofInstruction::RCR:
    case TypeofInstruction::ROL:
    case TypeofInstruction::ROR:
        return FlagsMask().set(static_cast<size_t>(Flagbit::CF))
                          .set(static_cast<size_t>(Flagbit::OF));
    case TypeofInstruction::AND:
    case TypeofInstruction::OR:
    case TypeofInstruction::XOR:
    case TypeofInstruction::TEST:
    case TypeofInstruction::SALSHL:
    case TypeofInstruction::SAR:
    case TypeofInstruction::SHR:
        return FlagsMask().set(static_cast<size_t>(Flagbit::PF))
                          .set(static_cast<size_t>(Flagbit::ZF))
                          .set(static_cast<size_t>(Flagbit::SF))
                          .set(static_cast<size_t>(Flagbit::CF))
                          .set(static_cast<size_t>(Flagbit::OF));
    
    
                        
    
    default:
        return FlagsMask(); // No flags affected for other instructions
    }
    
}

const std::array<InstructionFlagsInfo, static_cast<size_t>(TypeofInstruction::COUNT)> instructionFlagsInfo = {{
    {flagNeeded(TypeofInstruction::MOV), flagAffected(TypeofInstruction::MOV)},
    {flagNeeded(TypeofInstruction::ADD), flagAffected(TypeofInstruction::ADD)},
    {flagNeeded(TypeofInstruction::SUB), flagAffected(TypeofInstruction::SUB)},
    {flagNeeded(TypeofInstruction::LEA), flagAffected(TypeofInstruction::LEA)},
    {flagNeeded(TypeofInstruction::ADC), flagAffected(TypeofInstruction::ADC)},
    {flagNeeded(TypeofInstruction::SBB), flagAffected(TypeofInstruction::SBB)},
    {flagNeeded(TypeofInstruction::INC), flagAffected(TypeofInstruction::INC)},
    {flagNeeded(TypeofInstruction::DEC), flagAffected(TypeofInstruction::DEC)},
    {flagNeeded(TypeofInstruction::NEG), flagAffected(TypeofInstruction::NEG)},
    {flagNeeded(TypeofInstruction::CMP), flagAffected(TypeofInstruction::CMP)},
    {flagNeeded(TypeofInstruction::MUL), flagAffected(TypeofInstruction::MUL)},
    {flagNeeded(TypeofInstruction::IMUL), flagAffected(TypeofInstruction::IMUL)},
    {flagNeeded(TypeofInstruction::DIV), flagAffected(TypeofInstruction::DIV)},
    {flagNeeded(TypeofInstruction::IDIV), flagAffected(TypeofInstruction::IDIV)},
    {flagNeeded(TypeofInstruction::MOVZX), flagAffected(TypeofInstruction::MOVZX)},
    {flagNeeded(TypeofInstruction::MOVSX), flagAffected(TypeofInstruction::MOVSX)},
    {flagNeeded(TypeofInstruction::MOVSXD), flagAffected(TypeofInstruction::MOVSXD)},
    {flagNeeded(TypeofInstruction::PUSH), flagAffected(TypeofInstruction::PUSH)},
    {flagNeeded(TypeofInstruction::POP), flagAffected(TypeofInstruction::POP)},
    {flagNeeded(TypeofInstruction::AND), flagAffected(TypeofInstruction::AND)},
    {flagNeeded(TypeofInstruction::OR), flagAffected(TypeofInstruction::OR)},
    {flagNeeded(TypeofInstruction::XOR), flagAffected(TypeofInstruction::XOR)},
    {flagNeeded(TypeofInstruction::NOT), flagAffected(TypeofInstruction::NOT)},
    {flagNeeded(TypeofInstruction::TEST), flagAffected(TypeofInstruction::TEST)},
    {flagNeeded(TypeofInstruction::SALSHL), flagAffected(TypeofInstruction::SALSHL)},
    {flagNeeded(TypeofInstruction::SAR), flagAffected(TypeofInstruction::SAR)},
    {flagNeeded(TypeofInstruction::SHR), flagAffected(TypeofInstruction::SHR)},
    {flagNeeded(TypeofInstruction::RCL), flagAffected(TypeofInstruction::RCL)},
    {flagNeeded(TypeofInstruction::RCR), flagAffected(TypeofInstruction::RCR)},
    {flagNeeded(TypeofInstruction::ROL), flagAffected(TypeofInstruction::ROL)},
    {flagNeeded(TypeofInstruction::ROR), flagAffected(TypeofInstruction::ROR)},
    {flagNeeded(TypeofInstruction::JMP), flagAffected(TypeofInstruction::JMP)},
    {flagNeeded(TypeofInstruction::Jcc), flagAffected(TypeofInstruction::Jcc)}

}};





#endif // HAZARDUNIT_HPP