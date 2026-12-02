//for decodification of the instructions

// decoder.hpp
#ifndef DECODER_HPP
#define DECODER_HPP

#include "instruction.hpp"
#include "device.hpp"
#include <cstddef>




class Decoder : public FaultDevice
{
    
    public:
        Decoder() = default;
        ~Decoder() = default;
        
        //decode the instruction
        InstructionInfo lenghtOfInstruction(uint32_t opcode, const uint8_t prefix[4], uint8_t numPrefixes, bool rex, uint8_t rexprefix);
        static void fixTotalLengthPrefix(InstructionInfo& info);
        std::unique_ptr<Instruction> decodeInstruction(InstructionInfo instruction);

        void settingRM_SIBRegisters(Instruction* instruction);
        bool isRmUsedForAdressCalculation(Instruction* instruction);
        void setBooleanFlagsOperandsReadWrite(Instruction* instruction);
         //decode the  r/m operand
        static r_m decodeRM(std::byte r_m);
        //decode the SIB operand
        static SIB decodeSIB(std::byte sib);

        static void decodeInstructionOI(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionMI(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionMR(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionRM(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionFD(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionTD(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionI(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionM(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionM_ACC(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionRMI(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionO(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionD(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);
        static void decodeInstructionZO(Instruction* instruction, const InstructionInfo& instructionInfo, uint8_t position);

        
    private:

        //decode immediate value
        static void decodeImmediateValue(InstructionInfo instructionInfo, Instruction* instruction, uint8_t position);
        //setting the parameters of the instruction
        static void settingInstructionParameters(Instruction* instruction, InstructionInfo instructionInfo);
        //decode the displacement value
        static uint64_t decodeDisplacement(InstructionInfo instruction, uint8_t& position, uint8_t size);
        //decode the RM type instruction
        static void decodeRmInstruction(Instruction* instruction, InstructionInfo instructionInfo, uint8_t& position);



       


    
        //etc
};

constexpr std::array<bool, static_cast<size_t>(TypeofInstruction::COUNT)> destNeedRead = {{
    /* MOV   */ false, //mov instruction does not need to read the destination operand
    /* ADD   */ true,
    /* SUB   */ true,
    /* LEA   */ false, //lea instruction does not need to read the destination operand
    /* ADC   */ true,
    /* SBB   */ true,
    /* INC   */ true,
    /* DEC   */ true,
    /* NEG   */ true,
    /* CMP   */ true,
    /* MUL   */ true,
    /* IMUL  */ true,
    /* DIV   */ true,
    /* IDIV  */ true,
    /* MOVZX */ false, //movzx instruction does not need to read the destination operand
    /* MOVSX */ false, //movsx instruction does not need to read the destination operand
    /* MOVSXD*/ false, //movsxd instruction does not need to read the destination operand
    /* PUSH  */ false, 
    /* POP   */ false, 
    /* AND   */ true,
    /* OR    */ true,
    /* XOR   */ true,
    /* NOT   */ true,
    /* TEST  */ true,
    /* SAL/SHL*/true,
    /* SAR   */true,
    /* SHR   */true,
    /* RCL   */true,
    /* RCR   */true,
    /* ROL   */true,
    /* ROR   */true,
    /* JMP   */ false, //jmp instruction does not need to read the destination operand
    /* Jcc   */ false, //jcc instruction does not need to read the destination operand
    /* CALL  */ false, //call instruction does not need to read the destination operand
    /* RET   */ false  //ret instruction does not need to read the destination operand
}};
#endif // DECODER_HPP
