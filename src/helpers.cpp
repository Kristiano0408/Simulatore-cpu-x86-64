#include <cstdint>
#include <vector>
#include "helpers.hpp"
#include <string>
#include <iostream>
#include "registerFile.hpp"
#include "helpers/pipelineTypes.hpp"
#include "helpers/operandTypes.hpp"
#include "hazardUnit.hpp"


bool isPrefix(uint8_t byte)
{
    if (byte == 0x66 || byte == 0x67 || byte == 0xF0 || byte == 0xF2 || byte == 0xF3 || byte == 0x2E || byte == 0x3E || byte == 0x26 || byte == 0x64 || byte == 0x65 || byte == 0x36)
    {
        return true;
    }
    else
    {
        return false;
    }
}


Register decodeRegisterReg(uint8_t reg, uint8_t rexprefix)
{
    if (rexprefix & 0x04)
    {
        reg += 8;
    }

    
    switch (reg)
    {
        case 0:
            return Register::RAX;
        case 1:
            return Register::RCX;
        case 2:
            return Register::RDX;
        case 3:
            return Register::RBX;
        case 4:
            return Register::RSP;
        case 5:
            return Register::RBP;
        case 6:
            return Register::RSI;
        case 7:
            return Register::RDI;
        case 8:
            return Register::R8;
        case 9:
            return Register::R9;
        case 10:
            return Register::R10;
        case 11:
            return Register::R11;
        case 12:
            return Register::R12;
        case 13:
            return Register::R13;
        case 14:
            return Register::R14;
        case 15:
            return Register::R15;
        default:
            return Register::DummyRegister; // Unknown register
    }
}

Register decodeRegisterRM(uint8_t reg, uint8_t rexprefix, bool hasSIB)
{
    if (rexprefix & 0x01 && !hasSIB)
    {
        reg += 8;
    }
    
    switch (reg)
    {
        case 0:
            return Register::RAX;
        case 1:
            return Register::RCX;
        case 2:
            return Register::RDX;
        case 3:
            return Register::RBX;
        case 4:
            return Register::RSP;
        case 5:
            return Register::RBP;
        case 6:
            return Register::RSI;
        case 7:
            return Register::RDI;
        case 8:
            return Register::R8;
        case 9:
            return Register::R9;
        case 10:
            return Register::R10;
        case 11:
            return Register::R11;
        case 12:
            return Register::R12;
        case 13:
            return Register::R13;
        case 14:
            return Register::R14;
        case 15:
            return Register::R15;
        default:
            return Register::DummyRegister; // Unknown register
    }
}

Register decodeRegisterSIB_base(uint8_t reg, uint8_t rexprefix, bool hasSIB)
{
    if (rexprefix & 0x01 && hasSIB)
    {
        reg += 8;
    }

    switch (reg)
    {
        case 0:
            return Register::RAX;
        case 1:
            return Register::RCX;
        case 2:
            return Register::RDX;
        case 3:
            return Register::RBX;
        case 4:
            return Register::RSP;
        case 5:
            return Register::RBP;
        case 6:
            return Register::RSI;
        case 7:
            return Register::RDI;
        case 8:
            return Register::R8;
        case 9:
            return Register::R9;
        case 10:
            return Register::R10;
        case 11:
            return Register::R11;
        case 12:
            return Register::R12;
        case 13:
            return Register::R13;
        case 14:
            return Register::R14;
        case 15:
            return Register::R15;
        default:
            return Register::DummyRegister; // Unknown register
    }

}

Register decodeRegisterSIB_index(uint8_t reg, uint8_t rexprefix, bool hasSIB)
{
    if (rexprefix & 0x02 && hasSIB)
    {
        reg += 8;
    }

    switch (reg)
    {
        case 0:
            return Register::RAX;
        case 1:
            return Register::RCX;
        case 2:
            return Register::RDX;
        case 3:
            return Register::RBX;
        case 4:
            return Register::RSP;
        case 5:
            return Register::RBP;
        case 6:
            return Register::RSI;
        case 7:
            return Register::RDI;
        case 8:
            return Register::R8;
        case 9:
            return Register::R9;
        case 10:
            return Register::R10;
        case 11:
            return Register::R11;
        case 12:
            return Register::R12;
        case 13:
            return Register::R13;
        case 14:
            return Register::R14;
        case 15:
            return Register::R15;
        default:
            return Register::DummyRegister; // Unknown register
    }

}




//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
std::ostream& operator<<(std::ostream& os, const ComponentType& type)
{
    switch (type) {
    case ComponentType::CACHE: os << "CACHE"; break;
    case ComponentType::CACHE_L1: os << "CACHE_L1"; break;
    case ComponentType::CACHE_L2: os << "CACHE_L2"; break;
    case ComponentType::CACHE_L3: os << "CACHE_L3"; break;
    case ComponentType::RAM: os << "RAM"; break;
    case ComponentType::OPERAND: os << "OPERAND"; break;
    case ComponentType::ALU: os << "ALU"; break;
    case ComponentType::FPU: os << "FPU"; break;
    default: os << "UNKNOWN"; break;
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const EventType& type)
{
    switch (type) {
    case EventType::NONE: os << "NONE"; break;
    case EventType::CACHE_HIT: os << "CACHE_HIT"; break;
    case EventType::CACHE_MISS: os << "CACHE_MISS"; break;
    case EventType::RAM_ACCESS: os << "RAM_ACCESS"; break;
    case EventType::ERROR: os << "ERROR"; break;
    case EventType::CACHE_READ_ERROR: os << "CACHE_READ_ERROR"; break;
    case EventType::CACHE_WRITE_ERROR: os << "CACHE_WRITE_ERROR"; break;
    case EventType::RAM_READ_ERROR: os << "RAM_READ_ERROR"; break;
    case EventType::RAM_WRITE_ERROR: os << "RAM_WRITE_ERROR"; break;
    default: os << "UNKNOWN"; break;
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const ErrorType& type)
{
    switch (type) {
    case ErrorType::NONE: os << "NONE"; break;
    case ErrorType::INVALID_ADDRESS: os << "INVALID_ADDRESS"; break;
    case ErrorType::INVALID_SIZE: os << "INVALID_SIZE"; break;
    case ErrorType::OUT_OF_BOUNDS: os << "OUT_OF_BOUNDS"; break;
    case ErrorType::WRITE_FAIL: os << "WRITE_FAIL"; break;
    case ErrorType::READ_FAIL: os << "READ_FAIL"; break;
    default: os << "UNKNOWN"; break;
    }
    return os;
}

///////////////////////////////////////////////////////////////////////////////////////////////////

std::string toStringTypeofInstruction(TypeofInstruction type)
{
    switch (type) {
        case TypeofInstruction::MOV: return "MOV";
        case TypeofInstruction::ADD: return "ADD";
        case TypeofInstruction::SUB: return "SUB";
        case TypeofInstruction::LEA: return "LEA";
        case TypeofInstruction::ADC: return "ADC";
        case TypeofInstruction::SBB: return "SBB";
        case TypeofInstruction::INC: return "INC";
        case TypeofInstruction::DEC: return "DEC";
        case TypeofInstruction::NEG: return "NEG";
        case TypeofInstruction::CMP: return "CMP";
        case TypeofInstruction::MUL: return "MUL";
        case TypeofInstruction::IMUL: return "IMUL";
        case TypeofInstruction::DIV: return "DIV";
        case TypeofInstruction::IDIV: return "IDIV";
        case TypeofInstruction::MOVZX: return "MOVZX";
        case TypeofInstruction::MOVSX: return "MOVSX";
        case TypeofInstruction::MOVSXD: return "MOVSXD";
        case TypeofInstruction::PUSH: return "PUSH";
        case TypeofInstruction::POP: return "POP";
        case TypeofInstruction::AND: return "AND";
        case TypeofInstruction::OR: return "OR";
        case TypeofInstruction::XOR: return "XOR";
        case TypeofInstruction::NOT: return "NOT";
        case TypeofInstruction::TEST: return "TEST";
        case TypeofInstruction::SALSHL: return "SAL/SHL";
        case TypeofInstruction::SAR: return "SAR";
        case TypeofInstruction::SHR: return "SHR";
        case TypeofInstruction::ROL: return "ROL";
        case TypeofInstruction::ROR: return "ROR";
        case TypeofInstruction::RCL: return "RCL";
        case TypeofInstruction::RCR: return "RCR";
        case TypeofInstruction::JMP: return "JMP";
        case TypeofInstruction::Jcc: return "Jcc";
        case TypeofInstruction::CALL: return "CALL";
        case TypeofInstruction::RET: return "RET";
        case TypeofInstruction::COUNT: return "COUNT";
        default: return "UNKNOWN";
        }
}

std::string toStringAddressingMode(AddressingMode mode)
{
    switch (mode) {
        case AddressingMode::OI: return "OI";
        case AddressingMode::M: return "M";
        case AddressingMode::MI: return "MI";
        case AddressingMode::FD: return "FD";
        case AddressingMode::TD: return "TD";
        case AddressingMode::I: return "I";
        case AddressingMode::RM: return "RM";
        case AddressingMode::MR: return "MR";
        case AddressingMode::RMI: return "RMI";
        case AddressingMode::M_ACC: return "M_ACC";
        case AddressingMode::MC: return "MC";
        case AddressingMode::D: return "D";
        case AddressingMode::M1: return "M1";
        case AddressingMode::O: return "O";
        case AddressingMode::ZO: return "ZO";
        default: return "UNKNOWN";
    }
}

std::string toStringRegister(Register reg)
{
    switch (reg) {
        case Register::RAX: return "RAX";
        case Register::RBX: return "RBX";
        case Register::RCX: return "RCX";
        case Register::RDX: return "RDX";
        case Register::RSI: return "RSI";
        case Register::RDI: return "RDI";
        case Register::RSP: return "RSP";
        case Register::RBP: return "RBP";
        case Register::R8:  return "R8";
        case Register::R9:  return "R9";
        case Register::R10: return "R10";
        case Register::R11: return "R11";
        case Register::R12: return "R12";
        case Register::R13: return "R13";
        case Register::R14: return "R14";
        case Register::R15: return "R15";
        case Register::RIP: return "RIP";
        default:            return "UNKNOWN_REGISTER";
    }
}

ComponentType getComponentTypeFromCacheLevelType(CacheLevelType type)
{
    switch (type) {
        case CacheLevelType::L1I:
            return ComponentType::CACHE_L1;
        case CacheLevelType::L1D:
            return ComponentType::CACHE_L1;
        case CacheLevelType::L2:
            return ComponentType::CACHE_L2;
        case CacheLevelType::L3:
            return ComponentType::CACHE_L3;
        default:
            return ComponentType::CACHE; // Default to CACHE for NONE or unknown types
    }
}

std::string toStringCacheLevelType(CacheLevelType type)
{
    switch (type) {
        case CacheLevelType::L1I:
            return "L1I";
        case CacheLevelType::L1D:
            return "L1D";
        case CacheLevelType::L2:
            return "L2";
        case CacheLevelType::L3:
            return "L3";
        default:
            return "NONE"; // Default to NONE for unknown types
    }
}



std::string toStringFlag(Flagbit f)
{
    switch (f)
    {
        case Flagbit::CF: return "CF";
        case Flagbit::PF: return "PF";
        case Flagbit::AF: return "AF";
        case Flagbit::ZF: return "ZF";
        case Flagbit::SF: return "SF";
        case Flagbit::OF: return "OF";
        default: return "UNKNOWN";
    }
}


std::string toStringStageStatus(StageStatus status)
{
    switch (status)
    {
        case StageStatus::READY: return "READY";
        case StageStatus::STALLED: return "STALLED";
        case StageStatus::WAITING_MEMORY: return "WAITING_MEMORY";
        case StageStatus::MEMORY_DONE: return "MEMORY_DONE";
        case StageStatus::COMPLETED_BUT_BUFFER_FULL: return "COMPLETED_BUT_BUFFER_FULL";
        case StageStatus::WAITING_GUI_BUFFER1: return "WAITING_GUI_BUFFER1";
        case StageStatus::WAITING_GUI_EXECUTION: return "WAITING_GUI_EXECUTION";
        default: return "UNKNOWN";
    }
}

std::string toStringStageType(StageType stage)
{
    switch (stage)
    {
        case StageType::FETCH: return "FETCH";
        case StageType::DECODE: return "DECODE";
        case StageType::OPERAND_FETCH: return "OPERAND_FETCH";
        case StageType::EXECUTE: return "EXECUTE";
        case StageType::MEMORY: return "MEMORY";
        case StageType::WRITE_BACK: return "WRITE_BACK";
        default: return "UNKNOWN";
    }
}

std::string toStringOperandType(OperandType type)
{
    switch (type)
    {
        case OperandType::REGISTER: return "REGISTER";
        case OperandType::MEMORY: return "MEMORY";
        case OperandType::IMMEDIATE: return "IMMEDIATE";
        case OperandType::NONE: return "NONE";
        default: return "UNKNOWN";
    }
}


std::string toStringOperandRole(OperandRole role)
{
    switch (role)
    {
        case OperandRole::SRC: return "SRC";
        case OperandRole::DEST: return "DEST";
        case OperandRole::AUX: return "AUX";
        case OperandRole::RSP: return "RSP";
        case OperandRole::RIP: return "RIP";
        default: return "UNKNOWN";
    }
}
//////////////////////////////////////////////////////////////////////////////////////