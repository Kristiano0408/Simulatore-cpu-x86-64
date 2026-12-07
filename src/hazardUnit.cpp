#include "hazardUnit.hpp"

HazardUnit::HazardUnit(Pipeline& pipelineRef) : pipeline(pipelineRef), pipelineController(pipelineRef){

    setupEvents(); // Set up the events for the HazardUnit
};

HazardUnit::~HazardUnit() {};


void HazardUnit::setupEvents()
{
    // Register events for stage completions
    eventHandler.setContext(this); // Set the context for the event handler to this PipelineController instance
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::FETCH_COMPLETE, &HazardUnit::onFetchCompleteWrapper);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::DECODE_COMPLETE, &HazardUnit::onDecodeCompleteWrapper);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::OPERAND_FETCH_COMPLETE, &HazardUnit::onOperandFetchCompleteWrapper);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::EXECUTE_COMPLETE, &HazardUnit::onExecuteCompleteWrapper);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::MEMORY_COMPLETE, &HazardUnit::onMemoryStageCompleteWrapper);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::WRITE_BACK_COMPLETE, &HazardUnit::onWriteBackCompleteWrapper);

    // Register events for memory waiting and completion
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::MEMORY_WAITING, &HazardUnit::onWaitingMemoryWrapperMemoryStage);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::MEMORY_DONE, &HazardUnit::onMemoryDoneWrapperMemoryStage);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::MEMORY_WAITING_EXECUTE, &HazardUnit::onWaitingMemoryWrapperExecute);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::MEMORY_DONE_EXECUTE, &HazardUnit::onMemoryDoneWrapperExecute);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::MEMORY_WAITING_FETCH, &HazardUnit::onWaitingMemoryWrapperFetch);
    eventHandler.registerPipelineEvent(EventHandlerPipelineEventType::MEMORY_DONE_FETCH, &HazardUnit::onMemoryDoneWrapperFetch);

}


void HazardUnit::onFetchCompleteWrapper(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onFetchComplete();
}

void HazardUnit::onDecodeCompleteWrapper(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onDecodeComplete();
}

void HazardUnit::onOperandFetchCompleteWrapper(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onOperandFetchComplete();
}

void HazardUnit::onExecuteCompleteWrapper(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onExecuteComplete();
}

void HazardUnit::onMemoryStageCompleteWrapper(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    
    ///empty the  possibly stalled stages for write bacK
    Instruction* instr = hazardUnit->getPipeline().getMemoryStage().peekInstruction();
    if(instr == nullptr || instr->isEmpty())
    {
        return;
    }
    

   
    if(instr->getFlags().regToMem || (instr->getAuxOperand() != nullptr && instr->getAuxOperand()->getType() == OperandType::MEMORY))
    {
       
        hazardUnit->clearBuffersStalledForMemory(instr->getCore().InstructionId);
        //search if there is a stage that could be unstalled 
        hazardUnit->unstalledStages();
       
    }
    hazardUnit->getPipelineController().onMemoryStageComplete();
}

void HazardUnit::onWriteBackCompleteWrapper(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    WriteBackStage& writeBackStage = hazardUnit->getPipeline().getWriteBackStage();
    Instruction* instr = writeBackStage.peekInstruction();
    if(instr == nullptr || instr->isEmpty())
    {
        return;
    }
    if(instr->getCore().type == TypeofInstruction::JMP || 
        (instr->getCore().type == TypeofInstruction::Jcc && instr->getCore().notFlushNeeded == false) || instr->getCore().type == TypeofInstruction::CALL || instr->getCore().type == TypeofInstruction::RET)
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing pipeline due to JMP instruction with ID " + std::to_string(instr->getCore().InstructionId)));
      
        HazardUnitEventHandler* hazardUnitEventHandler = hazardUnit->getHazardUnitEventHandler();
        uint64_t instructionId = instr->getCore().InstructionId;
        if(hazardUnitEventHandler)
        {   
            hazardUnitEventHandler->triggerCPUEvent(EventHandlerHazardUnitEventType::ERASE_FLUSHED_CACHE_RESPONSES,instructionId);
            hazardUnitEventHandler->triggerCacheManagerEvent(EventHandlerHazardUnitEventType::ERASE_FLUSHED_CACHE_QUEUES, instructionId);
            
        }
        hazardUnit->pipeline.eraseExecuteEngineQueue(instructionId);
        hazardUnit->flushPipeline(instr->getCore().InstructionId);
        hazardUnit->eraseMapAboveID(instr->getCore().InstructionId);
    }
    ///empty the  possibly stalled stages for write bacK
    hazardUnit->clearBuffersStalledForWriteBack(instr->getCore().InstructionId);

    //search if there is a stage that could be unstalled 
    hazardUnit->unstalledStages();
       
    hazardUnit->getPipelineController().onWriteBackComplete();
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

void HazardUnit::onWaitingMemoryWrapperMemoryStage(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onWaitingMemory(StageType::MEMORY);
}

void HazardUnit::onWaitingMemoryWrapperFetch(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onWaitingMemory(StageType::FETCH);
}

void HazardUnit::onWaitingMemoryWrapperExecute(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onWaitingMemory(StageType::EXECUTE);
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void HazardUnit::onMemoryDoneWrapperFetch(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onMemoryDone(StageType::FETCH);
}

void HazardUnit::onMemoryDoneWrapperExecute(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onMemoryDone(StageType::EXECUTE);
}

void HazardUnit::onMemoryDoneWrapperMemoryStage(void* context)
{
    HazardUnit* hazardUnit = static_cast<HazardUnit*>(context);
    hazardUnit->getPipelineController().onMemoryDone(StageType::MEMORY);
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void HazardUnit::flushPipeline(uint64_t instructionId)
{
    DEBUG_LOG(debugLog("HazardUnit: Flushing pipeline starting from instruction ID " + std::to_string(instructionId)));
    
    //flushing fetch stage
    FetchStage& fetchStage = pipeline.getFetchStage();
    const InstructionInFlightInfo& inflightInfo = inflightInstructionInfoCallback(inflightInstructionInfoCtx);
    bool isFetching = inflightInfo.isFetching;
    uint64_t inflightInstructionId = inflightInfo.instructionId;
    if(fetchStage.getCurrentInstructionInfo().instructionId > instructionId || (isFetching && inflightInstructionId > instructionId))
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Fetch stage for instruction ID " + std::to_string(instructionId)));
        fetchStage.flushStage();
        if(isFetching && inflightInstructionId > instructionId)
        {
            inflightInstructionInfoCallbackSet(inflightInstructionInfoCtx);
        }
        flushQueueForStage(StageType::FETCH);
    }
    //flushing fetch-decode buffer
    FetchDecodeBuffer& fetchDecodeBuffer = pipeline.getFetchDecodeBuffer();
    if((fetchDecodeBuffer.valid || fetchDecodeBuffer.stalled) && fetchDecodeBuffer.instructionInfo.instructionId > instructionId)
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Fetch-Decode buffer for instruction ID " + std::to_string(instructionId)));   
        fetchDecodeBuffer.flush();
        flushQueueForStage(StageType::FETCH);
    }

    //flushing decode stage
    DecodeStage& decodeStage = pipeline.getDecodeStage();
    if((decodeStage.peekInstruction() != nullptr && decodeStage.peekInstruction()->getCore().InstructionId > instructionId) || (decodeStage.getInstructionToDecodeRef().instructionId > instructionId))
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Decode stage for instruction ID " + std::to_string(instructionId)));
        decodeStage.flushStage();
        flushQueueForStage(StageType::DECODE);
    }
    //flushing decode-operand fetch buffer
    DecodeOperandFetchBuffer& decodeOperandFetchBuffer = pipeline.getDecodeOperandFetchBuffer();
    if((decodeOperandFetchBuffer.valid || decodeOperandFetchBuffer.stalled) && decodeOperandFetchBuffer.peekInstruction() != nullptr && decodeOperandFetchBuffer.peekInstruction()->getCore().InstructionId > instructionId)
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Decode-Operand Fetch buffer for instruction ID " + std::to_string(instructionId)));
        decodeOperandFetchBuffer.flush();
        flushQueueForStage(StageType::DECODE);
    }

    //flushing operand fetch stage
    OperandFetchStage& operandFetchStage = pipeline.getOperandFetchStage();
    if(operandFetchStage.peekInstruction() != nullptr && operandFetchStage.peekInstruction()->getCore().InstructionId > instructionId)
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Operand Fetch stage for instruction ID " + std::to_string(instructionId)));
        operandFetchStage.flushStage();
        flushQueueForStage(StageType::OPERAND_FETCH);
    }
    //flushing operand fetch-execute buffer
    OperandFetchExecuteBuffer& operandFetchExecuteBuffer = pipeline.getOperandFetchExecuteBuffer();
    if((operandFetchExecuteBuffer.valid || operandFetchExecuteBuffer.stalled) && operandFetchExecuteBuffer.peekInstruction() != nullptr && operandFetchExecuteBuffer.peekInstruction()->getCore().InstructionId > instructionId)
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Operand Fetch-Execute buffer for instruction ID " + std::to_string(instructionId)));
        operandFetchExecuteBuffer.flush();
        flushQueueForStage(StageType::OPERAND_FETCH);
    }

    //flushing execute stage
    ExecuteStage& executeStage = pipeline.getExecuteStage();
    if(executeStage.peekInstruction() != nullptr && executeStage.peekInstruction()->getCore().InstructionId > instructionId)
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Execute stage for instruction ID " + std::to_string(instructionId)));
        executeStage.flushStage();
        flushQueueForStage(StageType::EXECUTE);
    }
    //Flushing execute-memory buffer
    ExecuteMemoryBuffer& executeMemoryBuffer = pipeline.getExecuteMemoryBuffer();
    if((executeMemoryBuffer.valid || executeMemoryBuffer.stalled) && executeMemoryBuffer.peekInstruction() != nullptr && executeMemoryBuffer.peekInstruction()->getCore().InstructionId > instructionId)
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Execute-Memory buffer for instruction ID " + std::to_string(instructionId)));
        executeMemoryBuffer.flush();
        flushQueueForStage(StageType::EXECUTE);
    }

    //flushing memory stage
    MemoryStage& memoryStage = pipeline.getMemoryStage();
    if(memoryStage.peekInstruction() != nullptr && memoryStage.peekInstruction()->getCore().InstructionId > instructionId)
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Memory stage for instruction ID " + std::to_string(instructionId)));
        memoryStage.flushStage();
        flushQueueForStage(StageType::MEMORY);
    }
    //flushing memory-write back buffer
    MemoryWriteBackBuffer& memoryWriteBackBuffer = pipeline.getMemoryWriteBackBuffer();
    if((memoryWriteBackBuffer.valid || memoryWriteBackBuffer.stalled) && memoryWriteBackBuffer.peekInstruction() != nullptr && memoryWriteBackBuffer.peekInstruction()->getCore().InstructionId > instructionId)
    {
        DEBUG_LOG(debugLog("HazardUnit: Flushing Memory-Write Back buffer for instruction ID " + std::to_string(instructionId)));
        memoryWriteBackBuffer.flush(); 
        flushQueueForStage(StageType::MEMORY); 
    }
    


    
}

void HazardUnit::flushQueueForStage(StageType stage)
{
    using Queue = FixedSizeQueueCacheFriendly<uint64_t, static_cast<size_t>(StageType::COUNT)>;

    Queue& queue = blockingInstructions[static_cast<size_t>(stage)];

    while(!queue.empty())
        queue.pop();
}

void HazardUnit::eraseMapAboveID(uint64_t instructionId)
{

    //forse da migliorare 
    uint64_t maxId = stageInstructionsInfo[static_cast<size_t>(StageType::FETCH)].instructionInfo.instructionID + 1; // +1 for security if the values on the hazards buffers are old

    for(uint64_t index = instructionId; index <= maxId; index++)
    {
        auto itWriteBack = stageStalledForWriteBack.find(index);

        if(itWriteBack != stageStalledForWriteBack.end())
            stageStalledForWriteBack.erase(itWriteBack);

        auto itMemory = stageStalledForMemory.find(index);

        if(itMemory != stageStalledForMemory.end())
            stageStalledForMemory.erase(itMemory);

    }

}



void HazardUnit::updateInstructionOperands(Instruction* instr,std::array<OperandInfo, static_cast<size_t>(OperandRole::COUNT)>& operands)
{
    if(instr == nullptr || instr->isEmpty())
    {
        for(auto& operand : operands)
        {
            operand = OperandInfo();
        }
        return;
    }

    if(instr->getSourceOperand() != nullptr)
    {
        Operand* srcOperand = instr->getSourceOperand();
        operands[static_cast<size_t>(OperandRole::SRC)].role = OperandRole::SRC;
        operands[static_cast<size_t>(OperandRole::SRC)].type = srcOperand->getType();
        operands[static_cast<size_t>(OperandRole::SRC)].needRead = true;
        operands[static_cast<size_t>(OperandRole::SRC)].needWrite = false;

        if(srcOperand->getType() == OperandType::REGISTER)
        {
            RegOperand* regOperand = static_cast<RegOperand*>(srcOperand);
            Register reg = static_cast<Register>(regOperand->getRegName());
            operands[static_cast<size_t>(OperandRole::SRC)].operandRef = reg;
        }
        else if(srcOperand->getType() == OperandType::MEMORY)
        {
            MemOperand* memOperand = static_cast<MemOperand*>(srcOperand);
            OperandInfo::MemoryReference memRef;
            memRef.address = memOperand->getAddress();
            memRef.accessLenght = srcOperand->getSize() / 8; // Convert size from bits to bytes
            operands[static_cast<size_t>(OperandRole::SRC)].operandRef = memRef;
        }
    }

    if(instr->getDestinationOperand() != nullptr)
    {
        Operand* destOperand = instr->getDestinationOperand();
        operands[static_cast<size_t>(OperandRole::DEST)].role = OperandRole::DEST;
        operands[static_cast<size_t>(OperandRole::DEST)].type = destOperand->getType();
        operands[static_cast<size_t>(OperandRole::DEST)].needRead = instr->getFlags().destNeedRead;
        operands[static_cast<size_t>(OperandRole::DEST)].needWrite = instr->getFlags().destNeedWrite;

        if(destOperand->getType() == OperandType::REGISTER)
        {
            RegOperand* regOperand = static_cast<RegOperand*>(destOperand);
            Register reg = static_cast<Register>(regOperand->getRegName());
            operands[static_cast<size_t>(OperandRole::DEST)].operandRef = reg;
        }
        else if(destOperand->getType() == OperandType::MEMORY)
        {
            MemOperand* memOperand = static_cast<MemOperand*>(destOperand);
            OperandInfo::MemoryReference memRef;
            memRef.address = memOperand->getAddress();
            memRef.accessLenght = destOperand->getSize() / 8; // Convert size from bits to bytes
            operands[static_cast<size_t>(OperandRole::DEST)].operandRef = memRef;
        }
    }

    if(instr->getAuxOperand() != nullptr)
    {
        Operand* auxOperand = instr->getAuxOperand();
        operands[static_cast<size_t>(OperandRole::AUX)].role = OperandRole::AUX;
        operands[static_cast<size_t>(OperandRole::AUX)].type = auxOperand->getType();
        operands[static_cast<size_t>(OperandRole::AUX)].needRead = instr->getFlags().auxNeedRead;
        operands[static_cast<size_t>(OperandRole::AUX)].needWrite = instr->getFlags().auxNeedWrite;

        if(auxOperand->getType() == OperandType::REGISTER)
        {
            RegOperand* regOperand = static_cast<RegOperand*>(auxOperand);
            Register reg = static_cast<Register>(regOperand->getRegName());
            operands[static_cast<size_t>(OperandRole::AUX)].operandRef = reg;
        }
    
    }

    if(instr->getRSPOperand() != nullptr)
    {
        Operand* rspOperand = instr->getRSPOperand();
        
        operands[static_cast<size_t>(OperandRole::RSP)].role = OperandRole::RSP;
        operands[static_cast<size_t>(OperandRole::RSP)].type = rspOperand->getType();
        if(rspOperand->getType() != OperandType::REGISTER)
        {
            return; // RSP operand should always be a register, if not it is not used
        }
        operands[static_cast<size_t>(OperandRole::RSP)].needRead = true; // RSP is always read for push/pop instructions
        operands[static_cast<size_t>(OperandRole::RSP)].needWrite = true; // RSP is always written for push/pop instructions

        if(rspOperand->getType() == OperandType::REGISTER)
        {
            RegOperand* regOperand = static_cast<RegOperand*>(rspOperand);
            Register reg = static_cast<Register>(regOperand->getRegName());
            operands[static_cast<size_t>(OperandRole::RSP)].operandRef = reg;
        }
    
    }

    return;
   
}



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void HazardUnit::updateFetchStageStatus()
{
    
    PipelineStageStatus& fetchStageInfo = stageInstructionsInfo[static_cast<size_t>(StageType::FETCH)];
    uint64_t& instructionId = fetchStageInfo.instructionInfo.instructionID;
    //get the data from the pipeline
    FetchStage& fetchStage = pipeline.getFetchStage();
    FetchDecodeBuffer& fetchDecodeBuffer = pipeline.getFetchDecodeBuffer();

    fetchStageInfo.stageStatusinfo.status = fetchStage.getStatus();
    fetchStageInfo.stageStatusinfo.bufferStalled = fetchDecodeBuffer.stalled;
   
    if(fetchDecodeBuffer.valid)
    {
        DEBUG_LOG(debugLog("Fetch stage info updated from fetch-decode buffer"));
        instructionId = fetchDecodeBuffer.instructionInfo.instructionId;
    }
    else if (fetchStage.getCurrentInstructionInfoRef().totalLength > 0)
    {   
        DEBUG_LOG(debugLog("Fetch stage info updated from fetch stage"));
        //extremly rare case, almost impossible, but for security reasons 
        instructionId = fetchStage.getCurrentInstructionInfoRef().instructionId;
    }

    return;

}

void HazardUnit::updateDecodeStageStatus()
{
    PipelineStageStatus& decodeStageInfo = stageInstructionsInfo[static_cast<size_t>(StageType::DECODE)];
    uint64_t& instructionId = decodeStageInfo.instructionInfo.instructionID;
    TypeofInstruction& type = decodeStageInfo.instructionInfo.typeofInstruction;
    InstructionFlagsInfo& flags = decodeStageInfo.instructionInfo.flagsInfo;
    DecodedRegistersInfo& decodedRegisters = decodeStageInfo.instructionInfo.decodedRegisters;
    bool& hasSIB = decodeStageInfo.instructionInfo.hasSIB;
    bool& rmUsed = decodeStageInfo.instructionInfo.rmRegUsedForAddress;
    


    DecodeStage& decodeStage = pipeline.getDecodeStage();
    DecodeOperandFetchBuffer& decodeOperandFetchBuffer = pipeline.getDecodeOperandFetchBuffer();

    decodeStageInfo.stageStatusinfo.status = decodeStage.getStatus();
    decodeStageInfo.stageStatusinfo.bufferStalled = decodeOperandFetchBuffer.stalled;

    if(decodeOperandFetchBuffer.valid)
    {
        Instruction* instr = decodeOperandFetchBuffer.decodedInstruction.get();
        InstructionCore& core = instr->getCore();
        InstructionFlags& instrFlags = instr->getFlags();
        instructionId = core.InstructionId;
        type = core.type;
        flags = instructionFlagsInfo[static_cast<size_t>(type)];
        decodedRegisters = DecodedRegistersInfo(core.rmReg, core.regReg, core.indexReg, core.baseReg);
        hasSIB = instrFlags.hasSIB;
        rmUsed = instrFlags.rmRegUsedForAddressCalculation;
        
    }
    else if (decodeStage.peekInstruction() != nullptr)
    {
        InstructionCore& core = decodeStage.peekInstruction()->getCore();
        InstructionFlags& instrFlags = decodeStage.peekInstruction()->getFlags();
        instructionId = core.InstructionId;
        type = core.type;
        flags = instructionFlagsInfo[static_cast<size_t>(type)];
        decodedRegisters = DecodedRegistersInfo(core.rmReg, core.regReg, core.indexReg, core.baseReg);
        hasSIB = instrFlags.hasSIB;
        rmUsed = instrFlags.rmRegUsedForAddressCalculation;
    }
    else
    {
        instructionId = 0;
        type = TypeofInstruction::COUNT;
        flags = {.flagsNeeded = FlagsMask(), .flagsAffected = FlagsMask()};
        decodedRegisters = DecodedRegistersInfo();
        hasSIB = false;
        rmUsed = false;

    }

    return;
    
}

void HazardUnit::updateOperandFetchStageStatus()
{
    PipelineStageStatus& operandFetchStageInfo = stageInstructionsInfo[static_cast<size_t>(StageType::OPERAND_FETCH)];
    uint64_t& instructionId = operandFetchStageInfo.instructionInfo.instructionID;
    TypeofInstruction& type = operandFetchStageInfo.instructionInfo.typeofInstruction;
    InstructionFlagsInfo& flags = operandFetchStageInfo.instructionInfo.flagsInfo;
    DecodedRegistersInfo& decodedRegisters = operandFetchStageInfo.instructionInfo.decodedRegisters;
    std::array<OperandInfo, static_cast<size_t>(OperandRole::COUNT)>& operands = operandFetchStageInfo.instructionInfo.operands;




    OperandFetchStage& operandFetchStage = pipeline.getOperandFetchStage();
    OperandFetchExecuteBuffer& operandFetchExecuteBuffer = pipeline.getOperandFetchExecuteBuffer();

    operandFetchStageInfo.stageStatusinfo.status = operandFetchStage.getStatus();
    operandFetchStageInfo.stageStatusinfo.bufferStalled = operandFetchExecuteBuffer.stalled;

   
    if(operandFetchExecuteBuffer.valid)
    {
        Instruction* instr = operandFetchExecuteBuffer.instructionWithOperands.get();
        InstructionCore& core = instr->getCore();
        instructionId = core.InstructionId;
        type = core.type;
        flags = instructionFlagsInfo[static_cast<size_t>(type)];
        if(instr->getCore().type == TypeofInstruction::Jcc)
        {
            updateFlagsNeededForJcc(flags.flagsNeeded, instr->getCore().opcode);
        }
        decodedRegisters = DecodedRegistersInfo(core.rmReg, core.regReg, core.indexReg, core.baseReg);
        updateInstructionOperands(instr, operands);
    }
    else if (operandFetchStage.peekInstruction() != nullptr)
    {
        Instruction* instr = operandFetchStage.peekInstruction();
        InstructionCore& core = instr->getCore();
        instructionId = core.InstructionId;
        type = core.type;
        flags = instructionFlagsInfo[static_cast<size_t>(type)];
        if(instr->getCore().type == TypeofInstruction::Jcc)
        {
            updateFlagsNeededForJcc(flags.flagsNeeded, instr->getCore().opcode);
        }
        decodedRegisters = DecodedRegistersInfo(core.rmReg, core.regReg, core.indexReg, core.baseReg);
        updateInstructionOperands(instr, operands);
    }
    else
    {
        instructionId = 0;
        type = TypeofInstruction::COUNT;
        flags = {.flagsNeeded = FlagsMask(), .flagsAffected = FlagsMask()};
        decodedRegisters = DecodedRegistersInfo();
        updateInstructionOperands(nullptr, operands);

    }

    return;
    



}

void HazardUnit::updateExecuteStageStatus()
{
    PipelineStageStatus& executeStageInfo = stageInstructionsInfo[static_cast<size_t>(StageType::EXECUTE)];
    uint64_t& instructionId = executeStageInfo.instructionInfo.instructionID;
    TypeofInstruction& type = executeStageInfo.instructionInfo.typeofInstruction;
    InstructionFlagsInfo& flags = executeStageInfo.instructionInfo.flagsInfo;
    DecodedRegistersInfo& decodedRegisters = executeStageInfo.instructionInfo.decodedRegisters;
    std::array<OperandInfo, static_cast<size_t>(OperandRole::COUNT)>& operands = executeStageInfo.instructionInfo.operands;

    ExecuteStage& executeStage = pipeline.getExecuteStage();
    ExecuteMemoryBuffer& executeMemoryBuffer = pipeline.getExecuteMemoryBuffer();

    executeStageInfo.stageStatusinfo.status = executeStage.getStatus();
    executeStageInfo.stageStatusinfo.bufferStalled = executeMemoryBuffer.stalled;
   
    if(executeMemoryBuffer.valid)
    {
        Instruction* instr = executeMemoryBuffer.executedInstruction.get();
        InstructionCore& core = instr->getCore();
        instructionId = core.InstructionId;
        type = core.type;
        flags = instructionFlagsInfo[static_cast<size_t>(type)];
        decodedRegisters = DecodedRegistersInfo(core.rmReg, core.regReg, core.indexReg, core.baseReg);
        updateInstructionOperands(instr, operands);
    }
    else if (executeStage.peekInstruction() != nullptr)
    {
        Instruction* instr = executeStage.peekInstruction();
        InstructionCore& core = instr->getCore();
        instructionId = core.InstructionId;
        type = core.type;
        flags = instructionFlagsInfo[static_cast<size_t>(type)];
        decodedRegisters = DecodedRegistersInfo(core.rmReg, core.regReg, core.indexReg, core.baseReg);
        updateInstructionOperands(instr, operands);
    }
    else
    {
        instructionId = 0;
        type = TypeofInstruction::COUNT;
        flags = {.flagsNeeded = FlagsMask(), .flagsAffected = FlagsMask()};
        decodedRegisters = DecodedRegistersInfo();
        updateInstructionOperands(nullptr, operands);

    }

    return;

}

void HazardUnit::updateMemoryStageStatus()
{
    PipelineStageStatus& memoryStageInfo = stageInstructionsInfo[static_cast<size_t>(StageType::MEMORY)];
    uint64_t& instructionId = memoryStageInfo.instructionInfo.instructionID;
    TypeofInstruction& type = memoryStageInfo.instructionInfo.typeofInstruction;
    InstructionFlagsInfo& flags = memoryStageInfo.instructionInfo.flagsInfo;
    DecodedRegistersInfo& decodedRegisters = memoryStageInfo.instructionInfo.decodedRegisters;
    std::array<OperandInfo, static_cast<size_t>(OperandRole::COUNT)>& operands = memoryStageInfo.instructionInfo.operands;

    MemoryStage& memoryStage = pipeline.getMemoryStage();
    MemoryWriteBackBuffer& memoryWriteBackBuffer = pipeline.getMemoryWriteBackBuffer();

    memoryStageInfo.stageStatusinfo.status = memoryStage.getStatus();
    memoryStageInfo.stageStatusinfo.bufferStalled = memoryWriteBackBuffer.stalled;
   
    if(memoryWriteBackBuffer.valid)
    {
        Instruction* instr = memoryWriteBackBuffer.memoryAccessedInstruction.get();
        InstructionCore& core = instr->getCore();
        instructionId = core.InstructionId;
        type = core.type;
        flags = instructionFlagsInfo[static_cast<size_t>(type)];
        decodedRegisters = DecodedRegistersInfo(core.rmReg, core.regReg, core.indexReg, core.baseReg);
        updateInstructionOperands(instr, operands);
    }
    else if (memoryStage.peekInstruction() != nullptr)
    {
        Instruction* instr = memoryStage.peekInstruction();
        InstructionCore& core = instr->getCore();
        instructionId = core.InstructionId;
        type = core.type;
        flags = instructionFlagsInfo[static_cast<size_t>(type)];
        decodedRegisters = DecodedRegistersInfo(core.rmReg, core.regReg, core.indexReg, core.baseReg);
        updateInstructionOperands(instr, operands);
    }
    else
    {
        instructionId = 0;
        type = TypeofInstruction::COUNT;
        flags = {.flagsNeeded = FlagsMask(), .flagsAffected = FlagsMask()};
        decodedRegisters = DecodedRegistersInfo();
        updateInstructionOperands(nullptr, operands);

    }

    return;

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void HazardUnit::unstalledStages()
{
    using Queue = FixedSizeQueueCacheFriendly<uint64_t,static_cast<size_t>(StageType::COUNT)>;

    
    for(uint8_t index = 0; index < static_cast<uint8_t>(StageType::COUNT); ++index)
    {
       
        Queue& queueBlockingStages = blockingInstructions[index];
        PipelineStageStatus& stageInfo = stageInstructionsInfo[index];
    
        if(!queueBlockingStages.empty() || !stageInfo.stageStatusinfo.bufferStalled)
        {
            continue; // Skip if there are still blocking instructions in the queue
        }
        StageType typeOfStage = static_cast<StageType>(index);
        switch (typeOfStage)
        {
            case StageType::DECODE:
           
                pipeline.getDecodeOperandFetchBuffer().stalled=false;        //only decode and operand fetch will stall due to the hazard in the nextstage
                break;
            case StageType::OPERAND_FETCH:
          
                pipeline.getOperandFetchExecuteBuffer().stalled=false;
                break;
            default:

                break;
        }


    }


}

void HazardUnit::clearBuffersStalledForWriteBack(uint64_t instructionId)
{   
    auto it = stageStalledForWriteBack.find(instructionId);

    
    if(it != stageStalledForWriteBack.end())
    {
        std::bitset<static_cast<size_t>(StageType::COUNT)>& stalledStages = it->second;
        for(size_t stageIndex = 0; stageIndex < static_cast<size_t>(StageType::COUNT); ++stageIndex)
        {
            if(stalledStages.test(stageIndex))
            {
                FixedSizeQueueCacheFriendly<uint64_t,static_cast<size_t>(StageType::COUNT)>& queueBlockingStages = blockingInstructions[static_cast<size_t>(stageIndex)];
                if(queueBlockingStages.empty())
                {
                    continue;
                }
                if(instructionId == queueBlockingStages.front())
                {
                    queueBlockingStages.pop();
                }
                else
                {
                    //this case should not happen but in future this will be covered for security, just a scan of the entire queue
                }
            }
            
        }
       stageStalledForWriteBack.erase(it);
    }

    
}

void HazardUnit::clearBuffersStalledForMemory(uint64_t instructionId)
{   
    auto it = stageStalledForMemory.find(instructionId);

    
    if(it != stageStalledForMemory.end())
    {
        std::bitset<static_cast<size_t>(StageType::COUNT)>& stalledStages = it->second;
        for(size_t stageIndex = 0; stageIndex < static_cast<size_t>(StageType::COUNT); ++stageIndex)
        {
            if(stalledStages.test(stageIndex))
            {
                FixedSizeQueueCacheFriendly<uint64_t,static_cast<size_t>(StageType::COUNT)>& queueBlockingStages = blockingInstructions[static_cast<size_t>(stageIndex)];
                if(queueBlockingStages.empty())
                {
                    continue;
                }
                if(instructionId == queueBlockingStages.front())
                {
                    queueBlockingStages.pop();
                }
                else
                {
                    //this case should not happen but in future this will be covered for security, just a scan of the entire queue
                }
            }
            
        }
       stageStalledForMemory.erase(it);
    }

    
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////

void HazardUnit::manageAdressCalculationHazards()
{
    // Implement logic to manage address calculation hazards based on the updated stage statuses
    // This function will be called after updating the stage statuses in execute_operation()
    DEBUG_LOG(debugLog("HazardUnit managing address calculation hazards..."));
  
    PipelineStageStatus& decodeStageInfo = stageInstructionsInfo[static_cast<size_t>(StageType::DECODE)];
    DecodedRegistersInfo& decodeDecodedRegisters = decodeStageInfo.instructionInfo.decodedRegisters;
    StageStatusInfo& decodeStageStatus = decodeStageInfo.stageStatusinfo;
    if(decodeStageStatus.bufferStalled)
    {
        DEBUG_LOG(debugLog("Decode stage is stalled, skipping address calculation hazard management."));
        return; // Skip if decode stage is stalled
    }
    if(decodeStageInfo.instructionInfo.typeofInstruction == TypeofInstruction::COUNT)
    {
        DEBUG_LOG(debugLog("Decode stage has no valid instruction, skipping address calculation hazard management."));
        return; // Skip if decode stage has no valid instruction
    }
    if(!decodeStageInfo.instructionInfo.hasSIB && !decodeStageInfo.instructionInfo.rmRegUsedForAddress)
    {
        DEBUG_LOG(debugLog("Decode stage instruction does not have SIB or RM register used for address calculation, skipping address calculation hazard management."));
        return; // Skip if decode stage instruction does not have SIB
    }
    Register decodeIndexRegister = decodeDecodedRegisters.indexReg;
    Register decodeBaseRegister = decodeDecodedRegisters.baseReg;
    Register decodeRMRegister = decodeDecodedRegisters.rmReg;
    if(decodeBaseRegister == Register::DummyRegister && decodeIndexRegister == Register::DummyRegister && decodeRMRegister == Register::DummyRegister)
    {
        DEBUG_LOG(debugLog("Decode stage instruction does not require address calculation, skipping hazard management."));
        return; // Skip if decode stage instruction does not require address calculation
    }

    

    uint8_t initialIndex = static_cast<uint8_t>(StageType::DECODE) + 1; // Start checking from the stage after decode
    uint8_t finalIndex = static_cast<uint8_t>(StageType::WRITE_BACK) - 1; // Check up to the memory stage (excluding write back cause when control happens write back is already done)
    bool needStall{};

    for(uint8_t stageIndex = finalIndex; stageIndex >= initialIndex; --stageIndex)
    {
        needStall = false;
        PipelineStageStatus& stageInfo = stageInstructionsInfo[static_cast<size_t>(stageIndex)];
        uint64_t stageInstructionId = stageInfo.instructionInfo.instructionID;

        if(blockingInstructions[static_cast<size_t>(StageType::DECODE)].isInside(stageInstructionId))
        {
            continue; // Skip empty stages
        }

        OperandInfo& stageDestOperand = stageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::DEST)];
        OperandInfo& stageAuxOperand = stageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::AUX)];
        OperandInfo& stageRspOperand = stageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::RSP)];
    

        bool stageDestOperandCouldCauseHazard = (stageDestOperand.type == OperandType::REGISTER && stageDestOperand.needWrite);
        bool stageAuxOperandCouldCauseHazard = (stageAuxOperand.type == OperandType::REGISTER && stageAuxOperand.needWrite);
        bool stageRSPOperandCouldCauseHazard = (stageRspOperand.type == OperandType::REGISTER && stageRspOperand.needWrite);

        // Check for hazards in the current stage
        if(stageDestOperandCouldCauseHazard)
        {
            Register destReg = std::get<Register>(stageDestOperand.operandRef);
         
            needStall = ((destReg == decodeBaseRegister) || (destReg == decodeIndexRegister)) || (destReg == decodeRMRegister) ? true : false;
        }
        if(stageAuxOperandCouldCauseHazard && !needStall)
        {
            Register auxReg = std::get<Register>(stageAuxOperand.operandRef);
            needStall = ((auxReg == decodeBaseRegister) || (auxReg == decodeIndexRegister)) || (auxReg == decodeRMRegister) ? true : false;
        }
        if(stageRSPOperandCouldCauseHazard && !needStall)
        {
            Register rspReg = std::get<Register>(stageRspOperand.operandRef);
            needStall = ((rspReg == decodeBaseRegister) || (rspReg == decodeIndexRegister)) ? true : false; //RSP is never used as RM register for address calculation, so we don't check that
        }



        if(needStall)
        {
            DEBUG_LOG(debugLog("Address calculation hazard detected between decode stage instruction ID " + std::to_string(decodeStageInfo.instructionInfo.instructionID) +
                                " and stage " + std::to_string(stageIndex) + " instruction ID " + std::to_string(stageInstructionId) + ". Stalling decode stage."));
            blockingInstructions[static_cast<size_t>(StageType::DECODE)].push(stageInstructionId);
            stageStalledForWriteBack[stageInstructionId].set(static_cast<size_t>(StageType::DECODE), true);
            decodeStageStatus.bufferStalled = true;
            pipeline.getDecodeOperandFetchBuffer().stalled = true;

        }

    }
}


void HazardUnit::manageRegisterHazards()
{
    // Implement logic to manage register hazards based on the updated stage statuses
    // This function will be called after updating the stage statuses in execute_operation()
    DEBUG_LOG(debugLog("HazardUnit managing register hazards..."));

    PipelineStageStatus& operandFetchStageInfo = stageInstructionsInfo[static_cast<size_t>(StageType::OPERAND_FETCH)];
    StageStatusInfo& operandFetchStageStatus = operandFetchStageInfo.stageStatusinfo;
    bool needFlags {};

    if(operandFetchStageStatus.bufferStalled)
    {
        DEBUG_LOG(debugLog("Operand fetch stage is stalled, skipping register hazard management."));
        return; // Skip if operand fetch stage is stalled
    }
    if(operandFetchStageInfo.instructionInfo.typeofInstruction == TypeofInstruction::COUNT)
    {
        DEBUG_LOG(debugLog("Operand fetch stage has no valid instruction, skipping register hazard management."));
        return; // Skip if operand fetch stage has no valid instruction
    }
    
    FlagsMask& flagsNeeded = operandFetchStageInfo.instructionInfo.flagsInfo.flagsNeeded;
    needFlags = flagsNeeded.any() ? true : false;
    


    OperandInfo& operandFetchSrcOperand = operandFetchStageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::SRC)];
    OperandInfo& operandFetchAuxOperand = operandFetchStageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::AUX)];
    OperandInfo& operandFetchRspOperand = operandFetchStageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::RSP)];


   

    uint8_t initialIndex = static_cast<uint8_t>(StageType::OPERAND_FETCH) + 1; // Start checking from the stage after operand fetch
    uint8_t finalIndex = static_cast<uint8_t>(StageType::WRITE_BACK) - 1; // Check up to the memory stage (excluding write back cause when control happens write back is already done)
    bool needStall{};
    bool needStallForFlags = false;
    for(uint8_t stageIndex = finalIndex; stageIndex >= initialIndex; --stageIndex)
    {
        
        needStall = false;
        PipelineStageStatus& stageInfo = stageInstructionsInfo[static_cast<size_t>(stageIndex)];
        uint64_t stageInstructionId = stageInfo.instructionInfo.instructionID;  
        if(stageInstructionId == 0)
        {
            continue; // Skip empty stages
        }

        if(blockingInstructions[static_cast<size_t>(StageType::OPERAND_FETCH)].isInside(stageInstructionId))
        {
            continue; // Skip empty stages
        }

        OperandInfo& stageDestOperand = stageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::DEST)];
        OperandInfo& stageAuxOperand = stageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::AUX)];
        OperandInfo& stageRspOperand = stageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::RSP)];

        bool stageDestOperandCouldCauseHazard = (stageDestOperand.type == OperandType::REGISTER && stageDestOperand.needWrite);
        bool stageAuxOperandCouldCauseHazard = (stageAuxOperand.type == OperandType::REGISTER && stageAuxOperand.needWrite);
        bool stageRSPOperandCouldCauseHazard = (stageRspOperand.type == OperandType::REGISTER && stageRspOperand.needWrite);

        bool stageInstructionAffectFlags = (stageInfo.instructionInfo.flagsInfo.flagsAffected.any()) ? true : false;
        FlagsMask& stageFlagsAffected = stageInfo.instructionInfo.flagsInfo.flagsAffected;
        if(needFlags && stageInstructionAffectFlags)
        {

            auto checkFlagsHazard = [&](Flagbit flag) -> bool
            {
                return flagsNeeded.test(static_cast<size_t>(flag)) && stageFlagsAffected.test(static_cast<size_t>(flag));
                
            };

            needStallForFlags = checkFlagsHazard(Flagbit::CF) || checkFlagsHazard(Flagbit::PF) || checkFlagsHazard(Flagbit::AF) ||
                                checkFlagsHazard(Flagbit::ZF) || checkFlagsHazard(Flagbit::SF) || checkFlagsHazard(Flagbit::OF);
        }

        if(!stageDestOperandCouldCauseHazard && !stageAuxOperandCouldCauseHazard && !stageRSPOperandCouldCauseHazard && !needStallForFlags)
        {
            continue; // Skip if the stage has no destination, aux, or RSP operand that could cause a hazard
        }

        auto manageRegisterHazardForOperand = [&](OperandInfo& operandFetchOperand, OperandInfo& stageDestOperand, OperandInfo& stageAuxOperand, OperandInfo& stageRspOperand, bool& needStall) -> bool
        {
            if(operandFetchOperand.type == OperandType::REGISTER && operandFetchOperand.needRead)
            {
                Register srcReg = std::get<Register>(operandFetchOperand.operandRef);
                if(stageDestOperandCouldCauseHazard)
                {
                    Register destReg = std::get<Register>(stageDestOperand.operandRef);
                    return (srcReg == destReg) ? true : false;
                }
                if(stageAuxOperandCouldCauseHazard && !needStall)
                {
                    Register auxReg = std::get<Register>(stageAuxOperand.operandRef);
                    return(srcReg == auxReg) ? true : false;
                }
                if(stageRSPOperandCouldCauseHazard && !needStall)
                {
                    Register rspReg = std::get<Register>(stageRspOperand.operandRef);
                    return (srcReg == rspReg) ? true : false;
                }
            }
            return false;
        };



        needStall =  manageRegisterHazardForOperand(operandFetchSrcOperand, stageDestOperand, stageAuxOperand, stageRspOperand, needStall) ||
                    manageRegisterHazardForOperand(operandFetchAuxOperand, stageDestOperand, stageAuxOperand, stageRspOperand, needStall) ||
                    manageRegisterHazardForOperand(operandFetchRspOperand, stageDestOperand, stageAuxOperand, stageRspOperand, needStall);
        
        if(needStall || needStallForFlags)
        {
            DEBUG_LOG(debugLog("Address calculation hazard detected between operand fetch stage instruction ID " + std::to_string(operandFetchStageInfo.instructionInfo.instructionID) +
                            " and stage " + toStringStageType(static_cast<StageType>(stageIndex)) + " instruction ID " + std::to_string(stageInstructionId) + ". Stalling operand fetch stage."));
            blockingInstructions[static_cast<size_t>(StageType::OPERAND_FETCH)].push(stageInstructionId);
            stageStalledForWriteBack[stageInstructionId].set(static_cast<size_t>(StageType::OPERAND_FETCH), true);
            operandFetchStageStatus.bufferStalled = true;
          
            pipeline.getOperandFetchExecuteBuffer().stalled = true;


        }

    }

}



void HazardUnit::manageMemoryHazards()
{
    // Implement logic to manage memory hazards based on the updated stage statuses
    // This function will be called after updating the stage statuses in execute_operation()
    DEBUG_LOG(debugLog("HazardUnit managing memory hazards..."));

    PipelineStageStatus& operandFetchStageInfo = stageInstructionsInfo[static_cast<size_t>(StageType::OPERAND_FETCH)];
    StageStatusInfo& operandFetchStageStatus = operandFetchStageInfo.stageStatusinfo;

    if(operandFetchStageStatus.bufferStalled)
    {
        DEBUG_LOG(debugLog("Operand fetch stage is stalled, skipping register hazard management."));
        return; // Skip if operand fetch stage is stalled
    }
    if(operandFetchStageInfo.instructionInfo.typeofInstruction == TypeofInstruction::COUNT)
    {
        DEBUG_LOG(debugLog("Operand fetch stage has no valid instruction, skipping register hazard management."));
        return; // Skip if operand fetch stage has no valid instruction
    }

    OperandInfo& operandFetchSrcOperand = operandFetchStageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::SRC)];
    OperandInfo& operandFetchAuxOperand = operandFetchStageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::AUX)];
    OperandInfo& operandFetchRspOperand = operandFetchStageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::RSP)];


   

    uint8_t initialIndex = static_cast<uint8_t>(StageType::OPERAND_FETCH) + 1; // Start checking from the stage after operand fetch
    uint8_t finalIndex = static_cast<uint8_t>(StageType::WRITE_BACK) - 1; // Check up to the memory stage (excluding write back cause when control happens write back is already done)
    bool needStall{};
    for(uint8_t stageIndex = finalIndex; stageIndex >= initialIndex; --stageIndex)
    {

        if(static_cast<StageType>(stageIndex) == StageType::MEMORY && (pipeline.getMemoryWriteBackBuffer().valid || (pipeline.getMemoryStage().peekInstruction() != nullptr && pipeline.getMemoryStage().peekInstruction()->isEmpty())))
        {
        
            //memory has already been accessed, so we don't need to check for memory hazards in this case
            continue;
        }
           
        needStall = false;
        PipelineStageStatus& stageInfo = stageInstructionsInfo[static_cast<size_t>(stageIndex)];
        uint64_t stageInstructionId = stageInfo.instructionInfo.instructionID;  

        if(blockingInstructions[static_cast<size_t>(StageType::OPERAND_FETCH)].isInside(stageInstructionId))
        {
            continue; // Skip empty stages
        }

        OperandInfo& stageDestOperand = stageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::DEST)];
        OperandInfo& stageAuxOperand = stageInfo.instructionInfo.operands[static_cast<size_t>(OperandRole::AUX)];

        bool stageDestOperandCouldCauseHazard = (stageDestOperand.type == OperandType::MEMORY && stageDestOperand.needWrite);
        bool stageAuxOperandCouldCauseHazard = (stageAuxOperand.type == OperandType::MEMORY && stageAuxOperand.needWrite);

        if(!stageDestOperandCouldCauseHazard && !stageAuxOperandCouldCauseHazard)
        {
            continue; // Skip if the stage has no destination, aux, or RSP operand that could cause a hazard
        }

        auto manageMemoryHazardForOperand = [&](OperandInfo& operandFetchOperand, OperandInfo& stageDestOperand, OperandInfo& stageAuxOperand, bool& needStall) -> bool
        {
            if(operandFetchOperand.type == OperandType::MEMORY && operandFetchOperand.needRead)
            {
                OperandInfo::MemoryReference srcMem = std::get<OperandInfo::MemoryReference>(operandFetchOperand.operandRef);
                if(stageDestOperandCouldCauseHazard)
                {
                    OperandInfo::MemoryReference destMem = std::get<OperandInfo::MemoryReference>(stageDestOperand.operandRef);
                
                    if(srcMem.address < destMem.address + destMem.accessLenght && srcMem.address + srcMem.accessLenght > destMem.address)
                    {
            
                        return true;
                    }
                    
                }                   
                if(stageAuxOperandCouldCauseHazard && !needStall)
                {
                    OperandInfo::MemoryReference auxMem = std::get<OperandInfo::MemoryReference>(stageAuxOperand.operandRef);
                    if(srcMem.address < auxMem.address + auxMem.accessLenght && srcMem.address + srcMem.accessLenght > auxMem.address)
                    {
                        return true;
                    }
                }
            }
            return false;
        };

        needStall =  manageMemoryHazardForOperand(operandFetchSrcOperand, stageDestOperand, stageAuxOperand, needStall) ||
                    manageMemoryHazardForOperand(operandFetchAuxOperand, stageDestOperand, stageAuxOperand, needStall);
        
        if(needStall)
        {
            DEBUG_LOG(debugLog("Address calculation hazard detected between operand fetch stage instruction ID " + std::to_string(operandFetchStageInfo.instructionInfo.instructionID) +
                            " and stage " + toStringStageType(static_cast<StageType>(stageIndex)) + " instruction ID " + std::to_string(stageInstructionId) + ". Stalling operand fetch stage."));
            blockingInstructions[static_cast<size_t>(StageType::OPERAND_FETCH)].push(stageInstructionId);
            stageStalledForMemory[stageInstructionId].set(static_cast<size_t>(StageType::OPERAND_FETCH), true);
            operandFetchStageStatus.bufferStalled = true;
            pipeline.getOperandFetchExecuteBuffer().stalled = true;


        }

    }

}

void HazardUnit::updateFlagsNeededForJcc(FlagsMask& flagsNeeded, uint32_t opcode)
{
    // Implement logic to update the flags needed for Jcc instructions based on the current state of the flags
    // This function will be called when a Jcc instruction is in the operand fetch stage and needs to check for flag hazards
    DEBUG_LOG(debugLog("HazardUnit updating flags needed for Jcc instruction..."));

    switch (opcode & 0xF)
    {
        case 0x0:
        case 0x1:
            flagsNeeded = FlagsMask().set(static_cast<size_t>(Flagbit::OF), true);
            break;
        case 0x2:
        case 0x3:
            flagsNeeded = FlagsMask().set(static_cast<size_t>(Flagbit::CF), true);
            break;
        case 0x4:
        case 0x5:
            flagsNeeded = FlagsMask().set(static_cast<size_t>(Flagbit::ZF), true);
            break;
        case 0x6:
        case 0x7:
            flagsNeeded = FlagsMask().set(static_cast<size_t>(Flagbit::CF), true).set(static_cast<size_t>(Flagbit::ZF), true);
            break;
        case 0x8:
        case 0x9:
            flagsNeeded = FlagsMask().set(static_cast<size_t>(Flagbit::SF), true);
            break;
        case 0xA:
        case 0xB:
            flagsNeeded = FlagsMask().set(static_cast<size_t>(Flagbit::PF), true);
            break;
        case 0xC:
        case 0xD:
            flagsNeeded = FlagsMask().set(static_cast<size_t>(Flagbit::SF), true).set(static_cast<size_t>(Flagbit::OF), true);
            break;
        case 0xE:
        case 0xF:
            flagsNeeded = FlagsMask().set(static_cast<size_t>(Flagbit::ZF), true).set(static_cast<size_t>(Flagbit::SF), true).set(static_cast<size_t>(Flagbit::OF), true);
            break;  
                
        default:
            break;
    }

}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void  HazardUnit::execute_operation() {

    updateMemoryStageStatus(); // Update the status of the memory stage // we need this info for detecting data hazards and control hazards
    updateExecuteStageStatus(); // Update the status of the execute stage // we need this info for detecting data hazards and control hazards
    updateOperandFetchStageStatus(); // Update the status of the operand fetch stage // we needhis info to block reg and memory access in execution 
    updateDecodeStageStatus(); // Update the status of the decode stage // we nedd his info to block OF for adress calculation 
    updateFetchStageStatus(); // Update the status of the fetch stage // we need this info dor detecting control hazards( id > idJMP)*/
    
    
    
    manageAdressCalculationHazards(); // Manage address calculation hazards based on the updated stage statuses
   
    manageRegisterHazards(); // Manage register hazards based on the updated stage statuses
    manageMemoryHazards(); // Manage memory hazards based on the updated stage statuses



    // Implement hazard detection and resolution logic here
    // This function will be called when the HazardUnit is ticked and the ticks_needed is reached
    DEBUG_LOG(debugLog("HazardUnit executing operation for hazard detection and resolution..."));
    // Example: Check for data hazards, control hazards, etc., and take appropriate actions
}