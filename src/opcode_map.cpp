#include "opcode_map.hpp"

//REMINDER: the legth of the instruction(for 16/32/64 bit mode)  is standardized to 32bit , the others sizes are modified with prefixes

//REMINDER: the sign extension is set  by the flag in the instruction details struct, with the rex there isa alway
//std::unordered_map<uint32_t, InstructionDetails> opcodeMap = 
ankerl::unordered_dense::map<uint32_t, InstructionDetails> opcodeMap =
{

    // Istruzioni MOV

    // Istruzioni MOV tra registro e immediato
    {0xB0, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "MOV AL, imm8"}},
    {0xB1, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "MOV CL, imm8"}},
    {0xB2, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "MOV DL, imm8"}},
    {0xB3, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "MOV BL, imm8"}},
    {0xB4, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "MOV SPL, imm8"}},
    {0xB5, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "MOV BPL, imm8"}},
    {0xB6, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "MOV SIL, imm8"}},
    {0xB7, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "MOV DIL, imm8"}},

    {0xB8, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, false, true, "MOV AX/EAX/RAX, imm16/imm32/imm64"}},
    {0xB9, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, false, true, "MOV CX/ECX/RCX, imm16/imm32/imm64"}},
    {0xBA, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, false, true, "MOV DX/EDX/RDX, imm16/imm32/imm64"}},
    {0xBB, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, false, true, "MOV BX/EBX/RBX, imm16/imm32/imm64"}},
    {0xBC, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, false, true, "MOV SP/ESP/RSP, imm16/imm32/imm64"}},
    {0xBD, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, false, true, "MOV BP/EBP/RBP, imm16/imm32/imm64"}},
    {0xBE, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, false, true, "MOV SI/ESI/RSI, imm16/imm32/imm64"}},
    {0xBF, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, false, true, "MOV DI/EDI/RDI, imm16/imm32/imm64"}},

    // Istruzioni MOV tra registro e registro/memoria
    {0x88, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "MOV r/m8, r8"}},
    {0x89, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "MOV r/m16/32/64, r16/32/64"}},
    {0x8A, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "MOV r8, r/m8"}},
    {0x8B, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "MOV r16/32/64, r/m16/32/64"}},

    //istuzioni move con offset
    {0xC6, {3, 1, 2, 2, 8, 8, 8, SignExtensionType::NONE, false, true, false, true, "MOV r/m8, imm8"}},
    {0xC7, {6, 1, 5, 2, 32, 32, 32, SignExtensionType::SIGN, true, true, false, true, "MOV r/m16/32/64, imm16/32/64"}},

    //itruzioni tra rax e memoria
    {0xA0, {5, 1, 4, 1, 8, 8, 8, SignExtensionType::NONE, false, false, true, false, "MOV AL, moffs8"}},
    {0xA1, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, true, false, "MOV EAX/RAX, moffs32/64"}},
    {0xA2, {5, 1, 4, 1, 8, 8, 8, SignExtensionType::NONE, false, false, true, false, "MOV moffs8, AL"}},
    {0xA3, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, false, false, true, false, "MOV moffs32/64, EAX/RAX"}},


    // Istruzioni ADD

    {0x04, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "ADD AL, imm8"}},
    {0x05, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::SIGN, true, false, false, true, "ADD EAX/RAX, imm16/imm32/imm64"}},
    {0x8000, {3, 1, 2, 2, 8, 8, 8, SignExtensionType::NONE, false, true, false, true, "ADD r/m8, imm8"}},
    {0x8100, {6, 1, 5, 2, 32, 32, 32, SignExtensionType::SIGN, true, true, false, true, "ADD r/m16/32/64, imm16/32/64"}},
    {0x8300, {3, 1, 2, 2, 8, 8, 32, SignExtensionType::SIGN, false, true, false, true, "ADD r/m16/32/64, imm8"}},

    {0x00, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "ADD r/m8, r8"}},
    {0x01, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "ADD r/m16/32/64, r16/32/64"}},
    {0x02, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "ADD r8 , r/m8"}},
    {0x03, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false ,true ,false ,false , "ADD r16/32/64 , r/m16/32/64"}},


    // Istruzioni SUB
    {0x2C, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "SUB AL, imm8"}},
    {0x2D, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::SIGN, true, false, false, true, "SUB  AX/EAX/RAX, imm16/imm32/imm64"}},
    {0x8005, {3, 1, 2, 2, 8, 8, 8, SignExtensionType::NONE, false, true, false, true, "SUB r/m8, imm8"}},
    {0x8105, {6, 1, 5, 2, 32, 32, 32, SignExtensionType::SIGN, true, true, false, true, "SUB r/m16/32/64, imm16/32/64"}},
    {0x8305, {3, 1, 2, 2, 8, 8, 8, SignExtensionType::SIGN, false, true, false, true, "SUB r/m16/32/64, imm8"}},

    {0x28, {2, 1, 1, 2, 0, 8 , 8 , SignExtensionType::NONE , false ,true ,false ,false , "SUB r/m8 , r8"}},
    {0x29, {2, 1, 1, 2, 0, 32 ,32 ,SignExtensionType::NONE ,false ,true ,false ,false , "SUB r/m16/32/64 , r16/32/64"}},
    {0x2A, {2, 1, 1, 2, 0, 8 , 8 , SignExtensionType::NONE , false ,true ,false ,false , "SUB r8 , r/m8"}},
    {0x2B, {2, 1, 1, 2, 0, 32 ,32 ,SignExtensionType::NONE ,false ,true ,false ,false , "SUB r16/32/64 , r/m16/32/64"}},

    // Istruzioni CMP (nessuna scrittura del risultato, aggiorna solo i flag)
    {0x3C, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "CMP AL, imm8"}},
    {0x3D, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::SIGN, true, false, false, true, "CMP AX/EAX/RAX, imm16/imm32/imm64"}},
    {0x8007, {3, 1, 2, 2, 8, 8, 8, SignExtensionType::NONE, false, true, false, true, "CMP r/m8, imm8"}},
    {0x8107, {6, 1, 5, 2, 32, 32, 32, SignExtensionType::SIGN, true, true, false, true, "CMP r/m16/32/64, imm16/32/64"}},
    {0x8307, {3, 1, 2, 2, 8, 8, 32, SignExtensionType::SIGN,false , true, false, true, "CMP r/m16/32/64, imm8"}},

    {0x38, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "CMP r/m8, r8"}},
    {0x39, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "CMP r/m16/32/64, r16/32/64"}},
    {0x3A, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "CMP r8, r/m8"}},
    {0x3B, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "CMP r16/32/64, r/m16/32/64"}},

    // Istruzioni ADC
    {0x14, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "ADC AL, imm8"}},
    {0x15, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::SIGN, true, false, false, true, "ADC EAX/RAX, imm16/imm32/imm64"}},
    {0x8002, {3, 1, 2, 2, 8, 8, 8, SignExtensionType::NONE, false, true, false, true, "ADC r/m8, imm8"}},
    {0x8102, {6, 1, 5, 2, 32, 32, 32, SignExtensionType::SIGN, true, true, false, true, "ADC r/m16/32/64, imm16/32/64"}},
    {0x8302, {3, 1, 2, 2, 8, 8, 32, SignExtensionType::SIGN, false, true, false, true, "ADC r/m16/32/64, imm8"}},
    {0x10, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "ADC r/m8, r8"}},
    {0x11, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "ADC r/m16/32/64, r16/32/64"}},
    {0x12, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "ADC r8, r/m8"}},
    {0x13, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "ADC r16/32/64, r/m16/32/64"}},

    // Istruzioni SBB
    {0x1C, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "SBB AL, imm8"}},
    {0x1D, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::SIGN,true, false, false, true, "SBB AX/EAX/RAX, imm16/imm32/imm64"}},
    {0x8003, {3, 1, 2, 2, 8, 8, 8, SignExtensionType::NONE, false, true, false, true, "SBB r/m8, imm8"}},
    {0x8103, {6, 1, 5, 2, 32, 32, 32, SignExtensionType::SIGN, true, true, false, true, "SBB r/m16/32/64, imm16/32/64"}},
    {0x8303, {3, 1, 2, 2, 8, 8, 8, SignExtensionType::SIGN, false, true, false, true, "SBB r/m16/32/64, imm8"}},
    {0x18, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "SBB r/m8, r8"}},
    {0x19, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "SBB r/m16/32/64, r16/32/64"}},
    {0x1A, {2, 1, 1, 2, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "SBB r8, r/m8"}},
    {0x1B, {2, 1, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "SBB r16/32/64, r/m16/32/64"}},

    // Istruzioni INC / DEC (Gruppo 4 per 8-bit, Gruppo 5 per 16/32/64-bit)
    {0xFE00, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "INC r/m8"}},
    {0xFE01, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "DEC r/m8"}},
    {0xFF00, {2, 1, 1, 1, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "INC r/m16/32/64"}},
    {0xFF01, {2, 1, 1, 1, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "DEC r/m16/32/64"}},

    // Istruzioni NEG (Gruppo 3, reg = 011b)
    {0xF603, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "NEG r/m8"}},
    {0xF703, {2, 1, 1, 1, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "NEG r/m16/32/64"}},

    // Istruzioni LEA
    {0x8D, {3, 1, 2, 2, 0, 32, 32, SignExtensionType::SIGN, false, true, false, false, "LEA r32, [r/m]"}},

    
    // MUL (1 operando, Gruppo 3, reg = 4)
    {0xF604, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "MUL r/m8"}},
    {0xF704, {2, 1, 1, 1, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "MUL r/m16/32/64"}},

    // IMUL (1 operando, Gruppo 3, reg = 5)
    {0xF605, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "IMUL r/m8"}},
    {0xF705, {2, 1, 1, 1, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "IMUL r/m16/32/64"}},

    // IMUL (2 operandi: IMUL reg, r/m)
    {0x0FAF, {3, 2, 1, 2, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "IMUL r16/32/64, r/m16/32/64"}},

    // IMUL (3 operandi: IMUL reg, r/m, imm)
    {0x6B, {3, 1, 2, 3, 8, 8, 32, SignExtensionType::SIGN, false, true, false, true, "IMUL r16/32/64, r/m16/32/64, imm8"}},
    {0x69, {6, 1, 5, 3, 32, 32, 32, SignExtensionType::SIGN, true, true, false, true, "IMUL r16/32/64, r/m16/32/64, imm16/32"}},

    // DIV (Gruppo 3, reg = 6)
    {0xF606, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "DIV r/m8"}},
    {0xF706, {2, 1, 1, 1, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "DIV r/m16/32/64"}},

    // IDIV (Gruppo 3, reg = 7)
    {0xF607, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "IDIV r/m8"}},
    {0xF707, {2, 1, 1, 1, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "IDIV r/m16/32/64"}},
    
    // MOVZX r16/32/64, r/m8   (0F B6)
    {0x0FB6, {3, 2, 1, 2, 0, 8, 32, SignExtensionType::ZERO, false, true, false, false, "MOVZX r16/32/64, r/m8"}},
    // MOVZX r32/64, r/m16     (0F B7)
    {0x0FB7, {3, 2, 1, 2, 0, 16, 32, SignExtensionType::ZERO, false, true, false, false, "MOVZX r32/64, r/m16"}},
    // MOVSX r16/32/64, r/m8   (0F BE)
    {0x0FBE, {3, 2, 1, 2, 0, 8, 32, SignExtensionType::SIGN, false, true, false, false, "MOVSX r16/32/64, r/m8"}},
    // MOVSX r32/64, r/m16     (0F BF)
    {0x0FBF, {3, 2, 1, 2, 0, 16, 32, SignExtensionType::SIGN, false, true, false, false, "MOVSX r32/64, r/m16"}},
    // MOVSXD r64, r/m32       (REX.W + 63)
    {0x63,   {2, 1, 1, 2, 0, 32, 64, SignExtensionType::SIGN, true, true, false, false, "MOVSXD r64, r/m32"}},

    //PUSH r/m16/32/64 (Gruppo 6, reg = 6)
    {0xFF06, {2, 1, 1, 1, 0, 32, 32,SignExtensionType::NONE,false, true, false, false, "PUSH r/m16/64"}},
    //PUSH r16/64
    {0X50, {1, 1, 0, 1, 0, 32, 32, SignExtensionType::NONE, false, false, false, false, "PUSH AX/RAX" }},
    {0X51, {1, 1, 0, 1, 0, 32, 32, SignExtensionType::NONE,false, false, false, false, "PUSH CX/RCX"}},
    {0X52, {1, 1, 0, 1, 0, 32, 32, SignExtensionType::NONE,false, false, false, false, "PUSH DX/RDX"}},
    {0X53, {1, 1, 0, 1, 0, 32, 32, SignExtensionType::NONE, false, false, false, false, "PUSH BX/RBX"}},
    {0X54, {1, 1, 0, 1, 0, 32, 32, SignExtensionType::NONE, false, false,false,false,"PUSH SP/RSP"}},
    {0X55,{1 ,1 ,0 ,1 ,0 ,32 ,32 ,SignExtensionType::NONE,false,false ,false ,false ,"PUSH BP/RBP"}},
    {0X56,{1 ,1 ,0 ,1 ,0 ,32 ,32 ,SignExtensionType::NONE,false,false ,false ,false ,"PUSH SI/RSI"}},
    {0X57,{1 ,1 ,0 ,1 ,0 ,32 ,32 ,SignExtensionType::NONE, false,false ,false ,false ,"PUSH DI/RDI"}},
    //PUSH imm8/16/32
    {0x6A, {2, 1, 1, 1, 8, 8, 32,SignExtensionType::NONE,false, false, false, true, "PUSH imm8"}},
    {0x68, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::SIGN, true, false, false, true, "PUSH imm16/32/64"}},

    //POP r/m16/64 (Gruppo 6, reg = 0)
    {0x8F00, {2, 1, 1, 1, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "POP r/m16/64"}},
    //POP r16/64
    {0x58, {1, 1, 0, 1, 0, 32, 32,SignExtensionType::NONE,false, false, false, false, "POP AX/RAX"}},
    {0x59, {1, 1, 0, 1, 0, 32, 32,SignExtensionType::NONE,false, false, false, false, "POP CX/RCX"}},
    {0x5A, {1, 1, 0, 1, 0, 32, 32,SignExtensionType::NONE,false, false, false, false, "POP DX/RDX"}},
    {0x5B,{1 ,1 ,0 ,1 ,0 ,32 ,32, SignExtensionType::NONE ,false, false ,false ,false ,"POP BX/RBX"}},
    {0x5C,{1 ,1 ,0 ,1 ,0 ,32 ,32 ,SignExtensionType::NONE, false, false ,false ,false ,"POP SP/RSP"}},
    {0x5D,{1 ,1 ,0 ,1 ,0 ,32 ,32, SignExtensionType::NONE,false ,false ,false ,false ,"POP BP/RBP"}},
    {0x5E,{1 ,1 ,0 ,1 ,0 ,32 ,32 ,SignExtensionType::NONE ,false, false ,false ,false ,"POP SI/RSI"}},
    {0x5F,{1 ,1 ,0 ,1 ,0 ,32 ,32 ,SignExtensionType::NONE ,false,false,false,false,"POP DI/RDI"}},

    // Istruzioni AND
    {0x24, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "AND AL, imm8"}},
    {0x25, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, true, false, false, true, "AND EAX/RAX, imm16/imm32/imm64"}},

    {0x8004, {3, 1, 2, 2, 8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true , "AND r/m8 , imm8"}},
    {0x8104,{6 ,1 ,5 ,2 ,32 ,32 ,32 ,SignExtensionType::NONE ,true ,true ,false ,true ,"AND r/m16/32/64 , imm16/32/64"}},
    {0x8304,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::SIGN ,false ,true ,false ,true ,"AND r/m16/32/64 , imm8"}},

    {0x20,{2 ,1 ,1 ,2 ,0 ,8 ,8 ,SignExtensionType::NONE ,false ,true,false,false,"AND r/m8,r8"}},
    {0x21,{2 ,1 ,1 ,2 ,0 ,32 ,32 ,SignExtensionType::NONE ,false,true,false,false,"AND r/m16/32/64,r16/32/64"}},
    {0x22,{2 ,1 ,1 ,2 ,0 ,8 ,8 ,SignExtensionType::NONE ,false,true,false,false,"AND r8,r/m8"}},
    {0x23,{2,1,1,2,0,32,32,SignExtensionType::NONE,false,true,false,false,"AND r16/32/64,r/m16/32/64"}},

    // Istruzioni OR
    {0x0C, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "OR AL, imm8"}},
    {0x0D, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, true, false, false, true, "OR EAX/RAX, imm16/imm32/imm64"}},

    {0x8001, {3, 1, 2, 2, 8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true , "OR r/m8 , imm8"}},
    {0x8101,{6 ,1 ,5 ,2 ,32 ,32 ,32 ,SignExtensionType::NONE ,true ,true ,false ,true ,"OR r/m16/32/64 , imm16/32"}},
    {0x8301,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::SIGN ,false ,true ,false ,true ,"OR r/m16/32/64 , imm8"}},

    {0x08,{2 ,1 ,1 ,2 ,0 ,8 ,8 ,SignExtensionType::NONE ,false,true,false,false,"OR r/m8,r8"}},
    {0x09,{2 ,1 ,1 ,2 ,0 ,32 ,32 ,SignExtensionType::NONE,false,true,false,false,"OR r/m16/32/64,r16/32/64"}},
    {0x0A,{2 ,1 ,1 ,2 ,0 ,8 ,8 ,SignExtensionType::NONE ,false,true,false,false,"OR r8,r/m8"}},
    {0x0B,{2,1,1,2,0,32,32,SignExtensionType::NONE,false,true,false,false,"OR r16/32/64,r/m16/32/64"}},

    //Istruzioni XOR
    {0x34, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "XOR AL, imm8"}},
    {0x35, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, true, false, false, true, "XOR EAX/RAX, imm16/imm32/imm64"}},

    {0x8006,{3 ,1 ,2 ,2 ,8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true ,"XOR r/m8 , imm8"}},
    {0x8106,{6 ,1 ,5 ,2 ,32 ,32 ,32 ,SignExtensionType::NONE ,true ,true ,false ,true ,"XOR r/m16/32/64 , imm16/32/64"}},
    {0x8306,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::SIGN ,false ,true ,false ,true ,"XOR r/m16/32/64 , imm8"}},


    {0x30,{2 ,1 ,1 ,2 ,0 ,8 ,8 ,SignExtensionType::NONE ,false ,true,false,false,"XOR r/m8,r8"}},
    {0x31,{2 ,1 ,1 ,2 ,0 ,32 ,32 ,SignExtensionType::NONE,false ,true,false,false,"XOR r/m16/32/64,r16/32/64"}},
    {0x32,{2 ,1 ,1 ,2 ,0 ,8 ,8 ,SignExtensionType::NONE ,false ,true,false,false,"XOR r8,r/m8"}},
    {0x33,{2,1,1,2,0,32,32,SignExtensionType::NONE,false,true,false,false,"XOR r16/32/64,r/m16/32/64"}},

    //Istruzioni NOT 
    {0xF602, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "NOT r/m8"}},
    {0xF702, {2, 1, 1, 1, 0, 32, 32, SignExtensionType::NONE, false, true, false, false, "NOT r/m16/32/64"}},

    //Istruzioni TEST
    {0xA8, {2, 1, 1, 1, 8, 8, 8, SignExtensionType::NONE, false, false, false, true, "TEST AL, imm8"}},
    {0xA9, {5, 1, 4, 1, 32, 32, 32, SignExtensionType::NONE, true, false, false, true, "TEST EAX/RAX, imm16/imm32/imm64"}},

    {0xF600,{3 ,1 ,2 ,2 ,8 ,8 ,8 ,SignExtensionType::NONE,false ,true ,false ,true ,"TEST r/m8 , imm8"}},
    {0xF700,{6 ,1 ,5 ,2 ,32 ,32 ,32 ,SignExtensionType::NONE ,true ,true ,false ,true ,"TEST r/m16/32/64 , imm16/32/64"}},

    {0x84,{2 ,1 ,1 ,2 ,0 ,8 ,8 ,SignExtensionType::NONE ,false,true,false,false,"TEST r/m8,r8"}},
    {0x85,{2 ,1 ,1 ,2 ,0 ,32 ,32 ,SignExtensionType::NONE ,false,true,false,false,"TEST r/m16/32/64,r16/32/64"}},

    //SAL/SHL
    {0xD004, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "SAL/SHL r/m8, 1"}},
    {0xD104, {2, 1, 1, 1, 0, 8, 32, SignExtensionType::NONE, false, true, false, false, "SAL/SHL r/m16/32/64, 1"}},

    {0xC004, {3, 1, 2, 2, 8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true , "SAL/SHL r/m8 , imm8"}},
    {0xC104,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::NONE ,false ,true ,false ,true ,"SAL/SHL r/m16/32/64 , imm8"}},

    {0xD204, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "SAL/SHL r/m8, CL"}},
    {0xD304, {2, 1, 1, 1, 0, 8, 32, SignExtensionType::NONE, false, true, false, false, "SAL/SHL r/m16/32/64, CL"}},

    //SAR
    {0xD007, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "SAR r/m8, 1"}},
    {0xD107, {2, 1, 1, 1, 0, 8, 32, SignExtensionType::NONE, false, true, false, false, "SAR r/m16/32/64, 1"}},

    {0xC007,{3 ,1 ,2 ,2 ,8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true ,"SAR r/m8 , imm8"}},
    {0xC107,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::NONE ,false ,true ,false ,true ,"SAR r/m16/32/64 , imm8"}},

    {0xD207,{2 ,1 ,1 ,1 ,0 ,8 ,8 ,SignExtensionType::NONE ,false ,true,false,false,"SAR r/m8,CL"}},
    {0xD307,{2 ,1 ,1 ,1 ,0 ,8 ,32 ,SignExtensionType::NONE,false,true,false,false,"SAR r/m16/32/64,CL"}},

    //SHR
    {0xD005, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "SHR r/m8, 1"}},
    {0xD105, {2, 1, 1, 1, 0, 8, 32, SignExtensionType::NONE, false, true, false, false, "SHR r/m16/32/64, 1"}},

    {0xC005,{3 ,1 ,2 ,2 ,8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true ,"SHR r/m8 , imm8"}},
    {0xC105,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::NONE ,false ,true ,false ,true ,"SHR r/m16/32/64 , imm8"}},

    {0xD205,{2 ,1 ,1 ,1 ,0 ,8 ,8 ,SignExtensionType::NONE,false,true,false,false,"SHR r/m8,CL"}},
    {0xD305,{2 ,1 ,1 ,1 ,0 ,8 ,32 ,SignExtensionType::NONE,false,true,false,false,"SHR r/m16/32/64,CL"}},


    //RCL
    {0xD002, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "RCL r/m8, 1"}},
    {0xD102, {2, 1, 1, 1, 0, 8, 32, SignExtensionType::NONE, false, true, false, false, "RCL r/m16/32/64, 1"}},

    {0xC002,{3 ,1 ,2 ,2 ,8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true ,"RCL r/m8 , imm8"}},
    {0xC102,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::NONE ,false ,true ,false ,true ,"RCL r/m16/32/64 , imm8"}},

    {0xD202,{2 ,1 ,1 ,1 ,0 ,8 ,8 ,SignExtensionType::NONE,false,true,false,false,"RCL r/m8,CL"}},
    {0xD302,{2 ,1 ,1 ,1 ,0 ,8 ,32 ,SignExtensionType::NONE,false,true,false,false,"RCL r/m16/32/64,CL"}},

    //RCR
    {0xD003, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "RCR r/m8, 1"}},
    {0xD103, {2, 1, 1, 1, 0, 8, 32, SignExtensionType::NONE, false, true, false, false, "RCR r/m16/32/64, 1"}},

    {0xC003,{3 ,1 ,2 ,2 ,8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true ,"RCR r/m8 , imm8"}},
    {0xC103,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::NONE ,false ,true ,false ,true ,"RCR r/m16/32/64 , imm8"}},

    {0xD203,{2 ,1 ,1 ,1 ,0 ,8 ,8 ,SignExtensionType::NONE,false,true,false,false,"RCR r/m8,CL"}},
    {0xD303,{2 ,1 ,1 ,1 ,0 ,8 ,32 ,SignExtensionType::NONE,false,true,false,false,"RCR r/m16/32/64,CL"}},

    //ROL
    {0xD000, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "ROL r/m8, 1"}},
    {0xD100, {2, 1, 1, 1, 0, 8, 32, SignExtensionType::NONE, false, true, false, false, "ROL r/m16/32/64, 1"}},

    {0xC000,{3 ,1 ,2 ,2 ,8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true ,"ROL r/m8 , imm8"}},
    {0xC100,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::NONE ,false ,true ,false ,true ,"ROL r/m16/32/64 , imm8"}},

    {0xD200,{2 ,1 ,1 ,1 ,0 ,8 ,8 ,SignExtensionType::NONE,false,true,false,false,"ROL r/m8,CL"}},
    {0xD300,{2 ,1 ,1 ,1 ,0 ,8 ,32 ,SignExtensionType::NONE,false,true,false,false,"ROL r/m16/32/64,CL"}},

    //ROR
    {0xD001, {2, 1, 1, 1, 0, 8, 8, SignExtensionType::NONE, false, true, false, false, "ROR r/m8, 1"}},
    {0xD101, {2, 1, 1, 1, 0, 8, 32, SignExtensionType::NONE, false, true, false, false, "ROR r/m16/32/64, 1"}},

    {0xC001,{3 ,1 ,2 ,2 ,8 ,8 ,8 ,SignExtensionType::NONE ,false ,true ,false ,true ,"ROR r/m8 , imm8"}},
    {0xC101,{3 ,1 ,2 ,2 ,8 ,8 ,32 ,SignExtensionType::NONE ,false ,true ,false ,true ,"ROR r/m16/32/64 , imm8"}},

    {0xD201,{2 ,1 ,1 ,1 ,0 ,8 ,8 ,SignExtensionType::NONE,false,true,false,false,"ROR r/m8,CL"}},
    {0xD301,{2 ,1 ,1 ,1 ,0 ,8 ,32 ,SignExtensionType::NONE,false,true,false,false,"ROR r/m16/32/64,CL"}},

    //JMP
    {0xEB, {2, 1, 1, 1, 8, 64, 64, SignExtensionType::SIGN, false, false, false, true, "JMP rel8"}},
    {0xE9, {5, 1, 4, 1, 32, 64, 64, SignExtensionType::SIGN, false, false, false, true, "JMP rel64"}}, // solo 64 bit, no 16/32

    {0xFF04, {2, 1, 1, 1, 0, 64, 64, SignExtensionType::NONE, false, false, false, true, "JMP r/m64"}},

    //JMPcc
    {0x70, {2, 1, 1, 1, 8, 64, 64, SignExtensionType::SIGN, false, false, false, true, "JO rel8"}},
    {0x71, {2, 1, 1, 1, 8, 64, 64, SignExtensionType::SIGN, false, false, false, true, "JNO rel8"}},
    {0x72, {2, 1, 1, 1, 8, 64, 64, SignExtensionType::SIGN, false, false, false, true, "JB/JC/JNAE rel8"}},
    {0x73,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN,false ,false ,false ,true ,"JNB/JNC/JAE rel8"}},
    {0x74,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN ,false ,false ,false ,true ,"JE/JZ rel8"}},
    {0x75,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN ,false ,false ,false ,true ,"JNE/JNZ rel8"}},
    {0x76,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN ,false ,false ,false ,true ,"JBE/JNA rel8"}},
    {0x77,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JA/JNBE rel8"}},
    {0x78,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JS rel8"}},
    {0x79,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JNS rel8"}},
    {0x7A,{2 ,1 ,1 ,1 ,8, 64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JP/JPE rel8"}},
    {0x7B,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JNP/JPO rel8"}},
    {0x7C,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JL/JNGE rel8"}},
    {0x7D,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JNL/JGE rel8"}},
    {0x7E,{2 ,1 ,1 ,1 ,8 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JLE/JNG rel8"}},
    {0x7F,{2 ,1 ,1 ,1 ,8, 64, 64, SignExtensionType::SIGN, false, false, false, true, "JNLE/JG rel8"}},

    {0xE3, {2, 1, 1, 1, 8, 64, 64, SignExtensionType::SIGN, false, false, false, true, "JCXZ/JECXZ/JRCXZ rel8"}}, //solo 64bit e 32bit 

    {0x0F80,{6 ,2 ,5 ,1 ,32 ,64 ,64 ,SignExtensionType::SIGN ,false ,false ,false ,true ,"JO rel32"}},
    {0x0F81,{6 ,2 ,5 ,1 ,32 ,64 ,64 ,SignExtensionType::SIGN ,false ,false ,false ,true ,"JNO rel32"}},
    {0x0F82,{6 ,2 ,5 ,1 ,32 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JB/JC/JNAE rel32"}},
    {0x0F83,{6,2,5,1,32,64,64,SignExtensionType::SIGN,false,false,false,true,"JNB/JNC/JAE rel32"}},
    {0x0F84,{6,2,5,1,32,64,64,SignExtensionType::SIGN,false,false,false,true,"JE/JZ rel32"}},
    {0x0F85,{6,2,5,1,32,64,64,SignExtensionType::SIGN,false,false,false,true,"JNE/JNZ rel32"}},
    {0x0F86,{6,2,5,1,32,64,64,SignExtensionType::SIGN,false,false,false,true,"JBE/JNA rel32"}},
    {0x0F87,{6,2,5,1,32,64,64,SignExtensionType::SIGN,false,false,false,true,"JA/JNBE rel32"}},
    {0x0F88,{6,2,5,1,32,64,64,SignExtensionType::SIGN,false,false,false,true,"JS rel32"}},
    {0x0F89,{6,2,5,1,32,64,64,SignExtensionType::SIGN,false,false,false,true,"JNS rel32"}},
    {0x0F8A,{6 ,2 ,5 ,1 ,32 ,64 ,64 ,SignExtensionType::SIGN ,false ,false ,false ,true ,"JP/JPE rel32"}},
    {0x0F8B,{6 ,2 ,5 ,1 ,32 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JNP/JPO rel32"}},
    {0x0F8C,{6 ,2 ,5 ,1 ,32 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JL/JNGE rel32"}},
    {0x0F8D,{6 ,2 ,5 ,1 ,32 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JNL/JGE rel32"}},
    {0x0F8E,{6 ,2 ,5 ,1 ,32 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JLE/JNG rel32"}},
    {0x0F8F,{6 ,2 ,5 ,1 ,32 ,64 ,64 ,SignExtensionType::SIGN,false,false,false,true,"JNLE/JG rel32"}},    


    //CALL
    {0xE8, {5, 1, 4, 1, 32, 64, 64, SignExtensionType::SIGN, false, false, false, true, "CALL rel32"}}, //solo 32bit 
    {0xFF02,{2 ,1 ,1 ,1 ,0 ,64 ,64 ,SignExtensionType::NONE ,false ,false ,false ,true ,"CALL r/m64"}}, //solo 64bit

    //RET
    {0xC3, {1, 1, 0, 1, 0, 64, 64, SignExtensionType::NONE, false, false, false, false, "RET"}},
    {0xC2,{3 ,1 ,2 ,1 ,16 ,64 ,64 ,SignExtensionType::NONE ,false ,false ,false ,true ,"RET imm16"}},



    







    /*
    
    // Istruzioni di controllo del flusso
    {0xEB, {2, 1, 1, "JMP rel8"}},
    {0xE9, {5, 1, 4, "JMP rel32"}},
    {0xE8, {5, 1, 4, "CALL rel32"}},
    {0xC3, {1, 1, 0, "RET"}},

    // Istruzioni di stack
    {0x50, {1, 1, 0, "PUSH r32"}},
    {0x58, {1, 1, 0, "POP r32"}},
    {0xFF, {2, 1, 1, "PUSH r/m32"}},
    {0x8F, {2, 1, 1, "POP r/m32"}},

    // Istruzioni logiche
    {0x24, {2, 1, 1, "AND AL, imm8"}},
    {0x25, {5, 1, 4, "AND EAX, imm32"}},
    {0x80, {3, 1, 2, "AND r/m8, imm8"}},
    {0x81, {6, 1, 5, "AND r/m32, imm32"}},

    // Istruzioni di moltiplicazione
    {0x0FAF, {3, 2, 1, "IMUL r32, r/m32"}},
    {0x0F38F1, {4, 3, 1, "CRC32 r32, r/m8"}},*/
};