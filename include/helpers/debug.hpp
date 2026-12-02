#ifndef DEBUG_HPP
#define DEBUG_HPP

#ifdef DEBUG
#define DEBUG_LOG(x) x
#else
#define DEBUG_LOG(x)
#endif

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "instructionTypes.hpp"
#include "result.hpp"
#include "pipelineTypes.hpp"
#include "operandTypes.hpp"
#ifdef DEBUG
    inline std::ofstream debugFile("debug.log", std::ios::trunc);
#endif

//debuging functions
inline void debugLog([[maybe_unused]] const std::string& message) 
{
    //print on a file
   
    
    
    #ifdef DEBUG    
    if (debugFile.is_open()) {
        debugFile << "[DEBUG] " << message << std::endl;
    } else {
        std::cerr << "Unable to open debug.log for writing." << std::endl;
    }
    #endif
}


template<typename T>
std::string to_string_hex(const T& value) {
    if constexpr (std::is_integral_v<T>) { // Solo tipi interi
        std::ostringstream oss;
        oss << "0x" 
            << std::hex << std::setw(sizeof(T)*2) << std::setfill('0') 
            << +value; // +value promuove i tipi piccoli
        return oss.str();
    }
    else 
    {
        return std::to_string(value); // fallback per altri tipi
    }
}


std::ostream& operator<<(std::ostream& os, const ErrorType& type);

std::ostream& operator<<(std::ostream& os, const EventType& type);

std::ostream& operator<<(std::ostream& os, const ComponentType& type);

std::string toStringTypeofInstruction(TypeofInstruction type);

std::string toStringAddressingMode(AddressingMode mode);

std::string toStringRegister(Register reg);

std::string toStringFlag(Flagbit f);

std::string toStringStageStatus(StageStatus status);

std::string toStringStageType(StageType stage);

std::string toStringOperandType(OperandType type);

enum class CacheLevelType : uint8_t;
std::string toStringCacheLevelType(CacheLevelType type);

enum class OperandRole : uint8_t;

std::string toStringOperandRole(OperandRole role);



#endif // DEBUG_HPP