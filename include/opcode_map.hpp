#ifndef OPCODE_MAP_HPP
#define OPCODE_MAP_HPP

#include "helpers/instructionTypes.hpp"
#include "third_party/unordered_dense.h"

// Struct for memorizing instruction details
struct InstructionDetails {
    size_t totalLength;  // Total length of the instruction in bytes
    size_t opcodeLength;  // Length of the opcode in bytes
    size_t additionalBytes;
    size_t numOperands;
    size_t immediateLength;
    size_t src_operand_length; // Length of source operand
    size_t dest_operand_length; // Length of destination operand
    SignExtensionType bit_extension; // Bit extension (0 if not extended, 1 for 0 extension, 2 for sign extension)
    bool rex_w_sensitive; // Indicates if the instruction is sensitive to REX.W prefix ( if 0 source and dest are 64 bit, if 1 sign extension to 64 bit for source)
    bool hasModRM;
    bool hasDisplacement;
    bool hasImmediate;
    const char* description;
};

// Dichiarazione esterna
extern ankerl::unordered_dense::map<uint32_t, InstructionDetails> opcodeMap;



#endif // OPCODE_MAP_HPP