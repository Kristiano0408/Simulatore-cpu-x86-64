#include "operandEngine.hpp"
#include "cache/cacheManager.hpp"
#include "cpu.hpp"
#include "eventHandler.hpp"
#include "eventLog.hpp"
#include "instruction.hpp"

void OperandEngine::sendReadRequest(Instruction* instruction, Operand* srcOperand, Operand* destOperand, Operand* auxOperand, Operand* rspOperand, void* callbackContext, void (*callback)(void* context), bool requiresAuxRead, bool requiresRSPRead)
{
    readQueue.push({.instruction = instruction, .srcOperand = srcOperand, .destOperand = destOperand, .auxOperand = auxOperand, .rspOperand = rspOperand, .requiresAuxRead = requiresAuxRead, .requiresRSPRead = requiresRSPRead, .callbackContext = callbackContext, .callback = callback});
}

void OperandEngine::sendWriteRequest(Instruction* instruction, Operand* operand, Operand* auxOperand,  Operand* ripOperand, Operand* rspOperand, uint64_t value, uint64_t auxValue, uint64_t ripValue, uint64_t rspValue, void* callbackContext, void (*callback)(void* context))
{
    writeQueue.push({.instruction = instruction, .operand = operand, .auxOperand = auxOperand, .ripOperand = ripOperand, .rspOperand = rspOperand, .value = value, .auxValue = auxValue, .ripValue = ripValue, .rspValue = rspValue, .callbackContext = callbackContext, .callback = callback});
}

void OperandEngine::execute_operation()
{

    // Process write operations
    if (!writeQueue.empty())
    {
        OperandContextWrite context = writeQueue.front();
        writeOperand(context.instruction, context.operand, context.auxOperand, context.ripOperand, context.rspOperand, context.value, context.auxValue, context.ripValue, context.rspValue, context.callbackContext, context.callback);
    }

    // Process read operations
    if (!readQueue.empty())
    {       
        OperandContextRead context = readQueue.front();
        temporaryValues& tempValues = context.instruction->getTemporaryValuesRef();
        if (!tempValues.isSrcValueReady)
        {
            readOperand(context.instruction, context.srcOperand, WhichOperand::SOURCE, context.callbackContext, context.callback);
        }
        if (!tempValues.isDestValueReady)
        {
            readOperand(context.instruction, context.destOperand, WhichOperand::DESTINATION, context.callbackContext, context.callback);
        }
        if (!tempValues.isAuxValueReady &&  context.requiresAuxRead && context.auxOperand != nullptr && context.auxOperand->getType() != OperandType::NONE)
        {
            readOperand(context.instruction, context.auxOperand, WhichOperand::AUXILIARY, context.callbackContext, context.callback);
        }
        else if (context.auxOperand == nullptr)
        {
            // If auxOperand is of type NONE, mark it as ready
            tempValues.isAuxValueReady = true;
        }
        if (!tempValues.isRSPValueReady && context.requiresRSPRead && context.rspOperand != nullptr && context.rspOperand->getType() != OperandType::NONE)
        {
            readOperand(context.instruction, context.rspOperand, WhichOperand::RSP, context.callbackContext, context.callback);
        }
        else if (context.rspOperand == nullptr)
        {
            // If rspOperand is of type NONE, mark it as ready
            tempValues.isRSPValueReady = true;
        }
    }
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void OperandEngine::eraseQueues(uint64_t instructionID)
{
    auto predicateRead = [](OperandContextRead ctxRead, void* ctx ) -> bool {
        uint64_t ID= *(static_cast<uint64_t*>(ctx));
        return ctxRead.instruction->getCore().InstructionId > ID;};

    auto predicateWrite = [](OperandContextWrite ctxRead, void* ctx ) -> bool {
        uint64_t ID= *(static_cast<uint64_t*>(ctx));
        return ctxRead.instruction->getCore().InstructionId > ID;};

    readQueue.eraseIf(predicateRead, &instructionID);
    writeQueue.eraseIf(predicateWrite, &instructionID);

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define readValue(type, getValueFunction, resultVariable)                                                                                                                          \
    DEBUG_LOG(debugLog("Reading from " + std::string(type) + " operand."));                                                                                                        \
    (resultVariable) = getValueFunction; \
    if ((resultVariable).status == OperandStatus::OK && instruction->getTemporaryValuesRef().isSrcValueReady && instruction->getTemporaryValuesRef().isDestValueReady && (instruction->getTemporaryValuesRef().isAuxValueReady || instruction->getAuxOperand()->getType() == OperandType::NONE) && (instruction->getTemporaryValuesRef().isRSPValueReady || instruction->getRSPOperand()->getType() == OperandType::NONE))             \
    {                                                                                                                                                                              \
        DEBUG_LOG(debugLog("OperandEngine: " + std::string(type) + " read completed for instruction with ID " + std::to_string(instruction->getCore().InstructionId)));            \
        executeEngineEventHandler.triggerExecuteEngineEvent(EventHandlerExecuteEngineEventType::OPERAND_COMPLETE_READ_EXECUTION);                                                  \
        readQueue.pop(); /* Remove the completed read operation from the queue */                                                                                                  \
    }

void OperandEngine::readOperand(Instruction* instruction, Operand* operand, WhichOperand  whichoperand, void* callbackContext, void (*callback)(void* context))
{
    DEBUG_LOG(debugLog("OperandEngine: Reading operand of type " + toStringOperandType(operand->getType()) + " for instruction with ID " +
                       std::to_string(instruction->getCore().InstructionId)));
    OperandResult result;
    switch (operand->getType())
    {
        case OperandType::REGISTER:
            readValue("register", getRegisterValue(instruction, operand, whichoperand), result);
            return;
        case OperandType::MEMORY:

            callback(callbackContext); // Call the callback function to initiate memory access(set teh corrisponding stage to WAITING_MEMORY)
            readValue("memory",

                      getMemoryValue(instruction, operand, executeEngineEventHandler.getContext(),
                                     executeEngineEventHandler.getCallback(EventHandlerExecuteEngineEventType::MEMORY_DONE_EXECUTE), whichoperand),
                      result);
            return;
        case OperandType::IMMEDIATE:
            readValue("immediate", getImmediateValue(instruction, operand, whichoperand), result);
            return;
        default:
            return;
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define writeValue(type, setValueFunction, resultVariable, callbackType)                 \
    DEBUG_LOG(debugLog("Writing to " + std::string(type) + " operand."));                \
    (resultVariable) = (setValueFunction);                                               \
    if ((resultVariable).status == OperandStatus::OK) {                                  \
        DEBUG_LOG(debugLog("OperandEngine: " + std::string(type) +                       \
            " write completed for instruction with ID " +                               \
            std::to_string(instruction->getCore().InstructionId)));                      \
        if ((callbackType) != EventHandlerExecuteEngineEventType::NONE) {                 \
            executeEngineEventHandler.triggerExecuteEngineEvent(callbackType);           \
            writeQueue.pop();                                                            \
        }                                                                                \
    }

void OperandEngine::writeOperand(Instruction* instruction, Operand* operand, Operand* auxOperand, Operand* ripOperand, Operand* rspOperand, uint64_t value, uint64_t auxValue, uint64_t ripValue, uint64_t rspValue, void* callbackContext, void (*callback)(void* context))
{
    DEBUG_LOG(debugLog("OperandEngine: Writing value " + std::to_string(value) + " to operand of type " + std::to_string(static_cast<uint8_t>(operand->getType())) +
                       " for instruction with ID " + std::to_string(instruction->getCore().InstructionId)));
    OperandResult result;
    switch (operand->getType())
    {
        case OperandType::REGISTER:
            // Most writes have no auxiliary destination. PUSH/POP update RSP
            // with a separate write request, so auxOperand is legitimately null.
            if(auxOperand != nullptr && auxOperand->getType() != OperandType::NONE && (instruction->getCore().addressingMode != AddressingMode::RMI)) {
                writeValue("register", setRegisterValue(auxOperand, auxValue), result, EventHandlerExecuteEngineEventType::NONE); // Write to auxOperand first
            }
            if(ripOperand != nullptr && ripOperand->getType() != OperandType::NONE) {
    
                writeValue("register", setRegisterValue(ripOperand, ripValue), result, EventHandlerExecuteEngineEventType::NONE); // Write to ripOperand
            }
            if(rspOperand != nullptr && rspOperand->getType() != OperandType::NONE) {
                writeValue("register", setRegisterValue(rspOperand, rspValue), result, EventHandlerExecuteEngineEventType::NONE); // Write to rspOperand
            }
         
            writeValue("register", setRegisterValue(operand, value), result, EventHandlerExecuteEngineEventType::OPERAND_COMPLETE_WRITE_WRITEBACK);
            return;
        case OperandType::MEMORY:
        DEBUG_LOG(debugLog("OperandEngine: Writing to memory operand for instruction with ID " + std::to_string(instruction->getCore().InstructionId)));
            callback(callbackContext); // Call the callback function to initiate memory access(set teh corrisponding stage to WAITING_MEMORY)
            writeValue("memory",
                       setMemoryValue(instruction, operand, value, executeEngineEventHandler.getContext(),
                                      executeEngineEventHandler.getCallback(EventHandlerExecuteEngineEventType::MEMORY_DONE)),
                       result, EventHandlerExecuteEngineEventType::OPERAND_COMPLETE_WRITE_MEMORY);
            return;
        default:
            return;
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

OperandResult OperandEngine::setRegisterValue(Operand* operand, uint64_t value)
{
    DEBUG_LOG(debugLog("OperandEngine: Setting register value to " + std::to_string(value) + " for operand of type " + std::to_string(static_cast<uint8_t>(operand->getType()))));
    auto* regOperand = static_cast<RegOperand*>(operand);

    Result result;
    uint8_t bitCount = operand->getSize();
    const uint64_t mask = (bitCount == 64) ? ~0ULL : ((1ULL << bitCount) - 1);


    // Applica la maschera coerente alla size del tipo
    const uint64_t valueMasked = value & mask;
   

    uint64_t& regValue = regOperand->getReg();

    if (bitCount == 32)
    
        regValue = valueMasked; // 32-bit (and 8-bit accumulator writes) zero-extend into the full 64-bit register
    else
    {
        regValue = (regValue & ~mask) | valueMasked; // Altrimenti, sovrascrivi l'intero registro
    }

        

    result.success = true;
    result.errorInfo.source = ComponentType::OPERAND;
    result.errorInfo.event = EventType::OPERAND_SET_VALUE;
    result.errorInfo.error = ErrorType::NONE;

    #ifdef GUI_ENABLED
        EventLog::getInstance().pushOperandDataLogEntry(std::move(result), valueMasked, operand->getType(), regOperand->getRegName());
    #endif

    return {.status = OperandStatus::OK, .value = 0};
}

OperandResult OperandEngine::getRegisterValue(Instruction* instruction, Operand* operand, WhichOperand whichoperand)
{
    auto* regOperand = static_cast<RegOperand*>(operand);
    Result result;
    uint64_t value{};
    uint64_t mask{};

    if (regOperand->getSize() == 64)
        mask = 0xFFFFFFFFFFFFFFFF;
    else
        mask = ((1ULL << (regOperand->getSize())) - 1);

    value = regOperand->getReg() & mask;

    result.success = true;
    result.errorInfo.source = ComponentType::OPERAND;
    result.errorInfo.event = EventType::OPERAND_GET_VALUE;
    result.errorInfo.error = ErrorType::NONE;
    switch (whichoperand)
    {
        case WhichOperand::SOURCE:
            instruction->getTemporaryValuesRef().srcValue = value;
            instruction->getTemporaryValuesRef().isSrcValueReady = true;
            break;
        case WhichOperand::DESTINATION:
            instruction->getTemporaryValuesRef().destValue = value;
            instruction->getTemporaryValuesRef().isDestValueReady = true;
            break;
        case WhichOperand::AUXILIARY:
            instruction->getTemporaryValuesRef().destHighValue = value;
            instruction->getTemporaryValuesRef().isAuxValueReady = true;
            break;
        case WhichOperand::RSP:
            instruction->getTemporaryValuesRef().rspValue = value;
            instruction->getTemporaryValuesRef().isRSPValueReady = true;
            break;
        default:
            break;
    }
    #ifdef GUI_ENABLED
        EventLog::getInstance().pushOperandDataLogEntry(std::move(result), value, operand->getType(), regOperand->getRegName());
    #endif

    return {.status = OperandStatus::OK, .value = value};
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

OperandResult OperandEngine::setImmediateValue(Operand* operand, uint64_t value)
{
    auto* immOperand = static_cast<ImmediateOperand*>(operand);
    Result result;

    immOperand->setValue(value);

    result.success = true;
    result.errorInfo = {.source = ComponentType::OPERAND, .event = EventType::OPERAND_SET_VALUE, .error = ErrorType::NONE};
    #ifdef GUI_ENABLED
        EventLog::getInstance().pushOperandDataLogEntry(std::move(result), value, operand->getType());
    #endif

    return {.status = OperandStatus::OK, .value = 0};
}

OperandResult OperandEngine::getImmediateValue(Instruction* instruction, Operand* operand, WhichOperand whichoperand)
{
    auto* immOperand = static_cast<ImmediateOperand*>(operand);

    Result result;
    result.success = true;
    result.errorInfo = {.source = ComponentType::OPERAND, .event = EventType::OPERAND_GET_VALUE, .error = ErrorType::NONE};
    temporaryValues& tempValues = instruction->getTemporaryValuesRef();
    switch (whichoperand)
    {
        case WhichOperand::SOURCE:
            tempValues.srcValue = immOperand->getValue();
            tempValues.isSrcValueReady = true;
            break;
        case WhichOperand::DESTINATION:
            tempValues.destValue = immOperand->getValue();
            tempValues.isDestValueReady = true;
            break;
        case WhichOperand::AUXILIARY:
            InstructionCore& core = instruction->getCore();
            if (core.type == TypeofInstruction::IMUL && core.addressingMode == AddressingMode::RMI)
            {
                uint8_t immBits = core.immediateNbit;
                uint64_t val = immOperand->getValue();
                int64_t immSigned = (immBits == 8) ? static_cast<int8_t>(val) : ((immBits == 16) ? static_cast<int16_t>(val) : static_cast<int32_t>(val));
                tempValues.auxValue = static_cast<uint64_t>(immSigned); // the sign-extended immediate value is stored in auxValue for IMUL with 3 operands
                

            }
            else 
                tempValues.auxValue = immOperand->getValue();
            
            tempValues.isAuxValueReady = true;

            break;
    }

    #ifdef GUI_ENABLED
        EventLog::getInstance().pushOperandDataLogEntry(std::move(result), immOperand->getValue(), operand->getType(), Register::DummyRegister);
    #endif
    return {.status = OperandStatus::OK, .value = immOperand->getValue()};
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

OperandResult OperandEngine::getMemoryValue(Instruction* instruction, Operand* operand, void* callbackContext, void (*callback)(void* context), WhichOperand whichoperand)
{
    InstructionCore& core = instruction->getCore();
    MemOperand* memOperand = static_cast<MemOperand*>(operand);

    Result result;
    if (memOperand->getSize() == 0)
    {
        result.success = false;
        result.errorInfo = {.source = ComponentType::OPERAND, .event = EventType::ERROR, .error = ErrorType::INVALID_SIZE};
        #ifdef GUI_ENABLED
            EventLog::getInstance().pushOperandDataLogEntry(std::move(result), uint64_t{0});
        #endif
        return {.status = OperandStatus::ERROR, .value = 0};
    }

    // extracting value first from cache, then from memory if necessary
    uint64_t value{};

    if (!memOperand->isReadRequestSent())
    {
        // sending the read request to the cache manager

        DEBUG_LOG(
            debugLog("MemOperand: Sending read request to address " + to_string_hex(memOperand->getAddress()) + " with size " + std::to_string(memOperand->getSize()) + " bytes."));
        memOperand->setReadRequestSent(true);
       
        TypeofData dataTypeSize;
        switch (memOperand->getSize())
        {
            case 8:
                dataTypeSize = TypeofData::UINT8_T;
                break;
            case 16:
                dataTypeSize = TypeofData::UINT16_T;
                break;
            case 32:
                dataTypeSize = TypeofData::UINT32_T;
                break;
            case 64:
                dataTypeSize = TypeofData::UINT64_T;
                break;
            default:
                dataTypeSize = TypeofData::UNKNOWN;
                break;
        }
        CacheRequest request(RequestType::READ, dataTypeSize, dataMemoryInterface.type, memOperand->getAddress(), MaxCPUInstructionLength{}, false, core.InstructionId,
                             callbackContext, callback);
        cacheManager.enqueRequest(std::move(request), dataMemoryInterface.type);

        result.success = false;
        result.errorInfo = {.source = ComponentType::OPERAND, .event = EventType::ERROR, .error = ErrorType::WAITING_MEMORY};
        #ifdef GUI_ENABLED
            EventLog::getInstance().pushOperandDataLogEntry(std::move(result), uint64_t{0});
        #endif
        return {.status = OperandStatus::WAITING_MEMORY, .value = 0};
    }

    // request already sent, waiting for completion

    DEBUG_LOG(debugLog("MemOperand: Read request already sent to address " + to_string_hex(memOperand->getAddress()) + ". Waiting for completion."));

    MaxCPUInstructionLength response;
    bool found = false;
    // checking if the request is completed
    cpu.findCacheResponse(core.InstructionId, response, found);

    if (found)
    {
    
        // request completed
        DEBUG_LOG(debugLog("MemOperand: Read request completed for address " + to_string_hex(memOperand->getAddress()) + "."));

        // extracting the result
        uint8_t numBytes = memOperand->getSize() / 8; // Convert size in bits to bytes
        std::memcpy(&value, response.data(), numBytes);

        cpu.eraseCacheResponseIfFound(core.InstructionId);
        memOperand->setReadRequestSent(false); // resetting the flag for future requests

        result.success = true;
        result.errorInfo = {.source = ComponentType::OPERAND, .event = EventType::OPERAND_GET_VALUE, .error = ErrorType::NONE};
        #ifdef GUI_ENABLED
            EventLog::getInstance().pushOperandDataLogEntry(std::move(result), value, operand->getType(), Register::DummyRegister);
        #endif
        switch (whichoperand)
        {
            case WhichOperand::SOURCE:
                instruction->getTemporaryValuesRef().srcValue = value;
                instruction->getTemporaryValuesRef().isSrcValueReady = true;
                break;
            case WhichOperand::DESTINATION:
                instruction->getTemporaryValuesRef().destValue = value;
                instruction->getTemporaryValuesRef().isDestValueReady = true;
                break;
            case WhichOperand::AUXILIARY:
                break;
        }

        return {.status = OperandStatus::OK, .value = value};
    }

    // request not completed 
    DEBUG_LOG(debugLog("MemOperand: Read request not completed for address " + to_string_hex(memOperand->getAddress()) + "."));
    return {.status = OperandStatus::WAITING_MEMORY, .value = 0};
}

OperandResult OperandEngine::setMemoryValue(Instruction* instruction, Operand* operand, uint64_t value, void* callbackContext, void (*callback)(void* context))
{
    InstructionCore& core = instruction->getCore();
    auto* memOperand = static_cast<MemOperand*>(operand);

    Result result;

    if (memOperand->getSize() == 0)
    {
        result.success = false;
        result.errorInfo = {.source = ComponentType::OPERAND, .event = EventType::ERROR, .error = ErrorType::INVALID_SIZE};
        #ifdef GUI_ENABLED
            EventLog::getInstance().pushOperandDataLogEntry(std::move(result), value);
        #endif
        return {.status = OperandStatus::ERROR, .value = 0};
    }

    TypeofData dataTypeSize = TypeofData::UNKNOWN;
    MaxCPUInstructionLength out{};                // Buffer per i dati da scrivere, dimensione massima di 16 byte
    uint8_t numBytes = memOperand->getSize() / 8; // Convert size in bits to bytes
    std::memcpy(out.data(), &value, numBytes);    // Copia i dati in out, rispettando la size dell'operando

    switch (memOperand->getSize())
    {
        case 8:
            dataTypeSize = TypeofData::UINT8_T;
            break;
        case 16:
            dataTypeSize = TypeofData::UINT16_T;
            break;
        case 32:
            dataTypeSize = TypeofData::UINT32_T;
            break;
        case 64:
            dataTypeSize = TypeofData::UINT64_T;
            break;
        default:
            dataTypeSize = TypeofData::UNKNOWN;
            break;
    }

    if (!memOperand->isWriteRequestSent())
    {
        // sending the write request to the cache manager

        // debugLog("MemOperand: Sending write request to address " + to_string_hex(this->address) + " with value " +
        // to_string_hex(v) + " and size " + std::to_string(this->size) + " bytes.");
        memOperand->setWriteRequestSent(true);

        CacheRequest request(RequestType::WRITE, dataTypeSize, dataMemoryInterface.type, memOperand->getAddress(), out, false, core.InstructionId, callbackContext, callback);
        cacheManager.enqueRequest(std::move(request), dataMemoryInterface.type);
        result.success = false;
        result.errorInfo = {.source = ComponentType::OPERAND, .event = EventType::ERROR, .error = ErrorType::WAITING_MEMORY};
        #ifdef GUI_ENABLED
            EventLog::getInstance().pushOperandDataLogEntry(std::move(result), uint64_t{0});
        #endif
        return {.status = OperandStatus::WAITING_MEMORY, .value = 0};
    }

    // request already sent, waiting for completion

    DEBUG_LOG(debugLog("MemOperand: Write request already sent to address " + to_string_hex(memOperand->getAddress()) + ". Waiting for completion."));

    // checking if the request is completed
    MaxCPUInstructionLength response;
    bool found = false;

    cpu.findCacheResponse(core.InstructionId, response, found);

    if (found)
    {   
        // request completed
        DEBUG_LOG(debugLog("MemOperand: Write request completed for address " + to_string_hex(memOperand->getAddress()) + "."));

        // extracting the result
        cpu.eraseCacheResponseIfFound(core.InstructionId);
        memOperand->setWriteRequestSent(false); // resetting the flag for future requests

        result.success = true;
        result.errorInfo = {.source = ComponentType::OPERAND, .event = EventType::OPERAND_SET_VALUE, .error = ErrorType::NONE};
        #ifdef GUI_ENABLED
            EventLog::getInstance().pushOperandDataLogEntry(std::move(result), value, operand->getType());
        #endif

        return {.status = OperandStatus::OK, .value = 0};
    }

    // request not completed
    DEBUG_LOG(debugLog("MemOperand: Write request not completed for address " + to_string_hex(memOperand->getAddress()) + "."));
    result.success = false;
    result.errorInfo = {.source = ComponentType::OPERAND, .event = EventType::ERROR, .error = ErrorType::WAITING_MEMORY};
    #ifdef GUI_ENABLED
        EventLog::getInstance().pushOperandDataLogEntry(std::move(result), value);
    #endif
    return {.status = OperandStatus::WAITING_MEMORY, .value = 0};
}
