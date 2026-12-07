#include "operands.hpp"
#include "addressCalculator.hpp"
#include "helpers/decoderHelper.hpp"
#include "instruction.hpp"
#include "registerFile.hpp"
#include "helpers/debug.hpp"
// namespace for operand fetching
// every addressing mode has its own function that take the istruction and the referecne to then bus for loading
// the right values inside the smart pointers that store the operands
namespace operandFetch
{

// fetching RM operands
void fetchRM(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    // declaring the registers (the type of the register is Register an enum class)
    Register source_register;
    Register destination_register;

    // getting the r/m byte
    r_m rm = core.rm;

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));

    // Case 1: operation between register and register (maybe you can use the regToReg boolean variable)
    if (rm.mod == 0b11)
    {
        source_register = core.rmReg;
        destination_register = core.regReg;

        auto sourceOperand = std::make_unique<RegOperand>(registers.getReg(source_register).raw(), source_register);
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(destination_register).raw(), destination_register);


        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));

        return;
    }

    // Case 2: operation between register and memory

    uint64_t address{calculatingAddressRM(i, registers)};

    destination_register = core.regReg;

    // For IMUL reg, r/m (RM mode) the destination is ALWAYS the ModRM.reg register,
    // even when r/m is a memory operand: memory is only read as the source, the
    // result is written back to reg (never back to memory).
    if (core.type == TypeofInstruction::IMUL)
    {
        auto sourceOperand = std::make_unique<MemOperand>(address);
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(destination_register).raw(), destination_register);
     

        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));

        return;
    }

    // Source operand is an address and destination is a register
    auto sourceOperand = std::make_unique<MemOperand>(address);
    auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(destination_register).raw(), destination_register);

    i->setSourceOperand(std::move(sourceOperand));
    i->setDestinationOperand(std::move(destinationOperand));
}

void fetchMR(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    // declaring the registers (the type of the register is Register an enum class)
    Register source_register;
    Register destination_register;

    // getting the r/m byte
    r_m rm = core.rm;

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));

    // creating the source operand
    auto sourceOperand = std::make_unique<Operand>();

    // Case 1: operation between register and register
    if (rm.mod == 0b11)
    {
        source_register = core.regReg;
        destination_register = core.rmReg;
        sourceOperand = std::make_unique<RegOperand>(registers.getReg(source_register).raw(), source_register);
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(destination_register).raw(), destination_register);

        // setting the source and destination operands
        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));

        return;
    }

    // Case 2: operation between register and memory

    // the address is calculated with the calculatingAddressR_M function
    // and the address is set to the destination operand
    uint64_t address{calculatingAddressRM(i, registers)};

    // the source is a register
    source_register = core.regReg;


    sourceOperand = std::make_unique<RegOperand>(registers.getReg(source_register).raw(), source_register);
    auto destinationOperand = std::make_unique<MemOperand>(address);

    i->setSourceOperand(std::move(sourceOperand));
    i->setDestinationOperand(std::move(destinationOperand));
}

void fetchFD(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    // operand constructors for source and destination operands

    // the destination is a register and the source is a memory address(displacement)
    auto sourceOperand = std::make_unique<MemOperand>(core.displacement);
    auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(Register::RAX).raw(), Register::RAX);

    i->setSourceOperand(std::move(sourceOperand));
    i->setDestinationOperand(std::move(destinationOperand));

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));
}

void fetchTD(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    // operand constructors for source and destination operands

    // the source is a register and the destination is a memory address(displacement)
    auto sourceOperand = std::make_unique<RegOperand>(registers.getReg(Register::RAX).raw(), Register::RAX);
    auto destinationOperand = std::make_unique<MemOperand>(core.displacement);

    i->setSourceOperand(std::move(sourceOperand));
    i->setDestinationOperand(std::move(destinationOperand));
    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));
}

void fetchOI(Instruction* i, RegisterFile& registers, uint32_t opcode)
{
    InstructionCore& core = i->getCore();
    Register register_name[16] = {Register::RAX, Register::RCX, Register::RDX, Register::RBX, Register::RSP, Register::RBP, Register::RSI, Register::RDI,
                                  Register::R8,  Register::R9,  Register::R10, Register::R11, Register::R12, Register::R13, Register::R14, Register::R15};

    // getting the register index from the opcode
    uint8_t reg_index = opcode & 0x07;

    // if Rex.b = 1, add 8 to the register index
    if ((RexMask::isREX_B((std::byte)core.rexprefix)) != 0)
    {
        reg_index += 8;
    }

    // operand constructors for destination operand
    // the source is an immediate value and the destination is a register
    auto sourceOperand = std::make_unique<ImmediateOperand>(core.value);
    auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(register_name[reg_index]).raw(), register_name[reg_index]);

    i->setSourceOperand(std::move(sourceOperand));           // no source operand for immediate move
    i->setDestinationOperand(std::move(destinationOperand)); // set destination operand to the register
    
    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));

}

void fetchO(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    Register register_name[16] = {Register::RAX, Register::RCX, Register::RDX, Register::RBX, Register::RSP, Register::RBP, Register::RSI, Register::RDI,
                                  Register::R8,  Register::R9,  Register::R10, Register::R11, Register::R12, Register::R13, Register::R14, Register::R15};

    // getting the register index from the opcode
    uint8_t reg_index = core.opcode & 0x07;

    // if Rex.b = 1, add 8 to the register index
    if ((RexMask::isREX_B((std::byte)core.rexprefix)) != 0)
    {
        reg_index += 8;
    }

    if(i->getCore().type == TypeofInstruction::PUSH)
    {
        Reg& rspReg = registers.getReg(Register::RSP);
        uint64_t newRspValue = rspReg.raw() - 8;

        // Keep a reference to the actual RSP register, not the local snapshot.
        auto RSPOperand = std::make_unique<RegOperand>(rspReg.raw(), Register::RSP);
        // operand constructors for source operand
        // the source is a register and the destination is the stack (no destination operand)
        auto sourceOperand = std::make_unique<RegOperand>(registers.getReg(register_name[reg_index]).raw(), register_name[reg_index]);

        auto destinationOperand = std::make_unique<MemOperand>(newRspValue); // the destination is the stack (no destination operand)

        i->setSourceOperand(std::move(sourceOperand)); // set source operand to the register
        i->setDestinationOperand(std::move(destinationOperand)); // set destination operand to the stack
        i->setRSPOperand(std::move(RSPOperand)); // set RSP operand to the stack
    }
    else if(i->getCore().type == TypeofInstruction::POP)
    {
        Reg& rspReg = registers.getReg(Register::RSP);
        uint64_t currentRspValue = rspReg.raw();


        // operand constructors for destination operand
        // the source is the stack (no source operand) and the destination is a register
        // Keep a reference to the actual RSP register, not the local snapshot.
        auto RSPOperand = std::make_unique<RegOperand>(rspReg.raw(), Register::RSP);
        auto sourceOperand = std::make_unique<MemOperand>(currentRspValue); // the source is the stack (no source operand)
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(register_name[reg_index]).raw(), register_name[reg_index]);

        i->setDestinationOperand(std::move(destinationOperand)); // set destination operand to the register
        i->setSourceOperand(std::move(sourceOperand)); // set source operand to the stack
        i->setRSPOperand(std::move(RSPOperand)); // set RSP operand to the stack
    }   

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));
}
   

void fetchMI(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    // getting the r/m byte
    r_m rm = core.rm;

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));

    auto sourceOperand = std::make_unique<Operand>();
    if (rm.mod == 0b11)
    {
        Register destination_register = core.rmReg;

        
        if(core.addressingMode == AddressingMode::M1)
        {
            // the source is an immediate value and the destination is a register
            sourceOperand = std::make_unique<ImmediateOperand>(0x01); //for M1 the source operand is always 1 (used for shift instructions)
        }
        else
            sourceOperand = std::make_unique<ImmediateOperand>(core.value);



        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(destination_register).raw(), destination_register);

        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand)); // set destination operand to the register

        return;
    }

    uint64_t address{calculatingAddressRM(i, registers)};

    if(core.addressingMode == AddressingMode::M1)
        // the source is an immediate value and the destination is a memory address
        sourceOperand = std::make_unique<ImmediateOperand>(0x01); //for M1 the source operand is always 1 (used for shift instructions)
    else
        sourceOperand = std::make_unique<ImmediateOperand>(core.value);

    auto destinationOperand = std::make_unique<MemOperand>(address);

    i->setSourceOperand(std::move(sourceOperand));           // no source operand for immediate move
    i->setDestinationOperand(std::move(destinationOperand)); // set destination operand to the register
}

void fetchI(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));    
    auto sourceOperand = std::make_unique<ImmediateOperand>(core.value);
    if (core.type == TypeofInstruction::PUSH)
    {
        auto destinationOperand = std::make_unique<MemOperand>(registers.getReg(Register::RSP).raw() - 8);
        auto RSPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RSP).raw(), Register::RSP);
        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));
        i->setRSPOperand(std::move(RSPOperand));
        return;
    }
    if(core.type == TypeofInstruction::RET)
    {
        auto sourceOperand = std::make_unique<MemOperand>(registers.getReg(Register::RSP).raw());
        auto auxOperand = std::make_unique<ImmediateOperand>(core.value);
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
        auto RSPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RSP).raw(), Register::RSP);
        i->setSourceOperand(std::move(sourceOperand));
        i->setAuxOperand(std::move(auxOperand));
        i->setDestinationOperand(std::move(destinationOperand));
        i->setRSPOperand(std::move(RSPOperand));
        return;
    }

    // the source is an immediate value and the destination is a register
    auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(Register::RAX).raw(), Register::RAX);

    i->setSourceOperand(std::move(sourceOperand));
    i->setDestinationOperand(std::move(destinationOperand));
}

void fetchLEA(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    
    uint64_t address{calculatingAddressRM(i, registers)};

    Register destination_register = core.regReg;

    // The EA is the VALUE (not a memory address to read from)
    auto sourceOperand = std::make_unique<ImmediateOperand>(address);
    auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(destination_register).raw(), destination_register);
    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);

    i->setSourceOperand(std::move(sourceOperand));
    i->setDestinationOperand(std::move(destinationOperand));
    i->setRIPOperand(std::move(RIPOperand));
}

void fetchM(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    InstructionFlags& flags = i->getFlags();
    r_m rm = core.rm;

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));

    if (core.type == TypeofInstruction::PUSH)
    {
        std::unique_ptr<Operand> sourceOperand;
        if (rm.mod == 0b11)
        {
            Register sourceReg = core.rmReg;
            sourceOperand = std::make_unique<RegOperand>(registers.getReg(sourceReg).raw(), sourceReg);
        }
        else
        {
            sourceOperand = std::make_unique<MemOperand>(calculatingAddressRM(i, registers));
        }
        auto destinationOperand = std::make_unique<MemOperand>(registers.getReg(Register::RSP).raw() - 8);
        auto RSPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RSP).raw(), Register::RSP);
        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));
        i->setRSPOperand(std::move(RSPOperand));
        return;
    }

    if (core.type == TypeofInstruction::POP)
    {
        std::unique_ptr<Operand> destinationOperand;
        if (rm.mod == 0b11)
        {
            Register destinationReg = core.rmReg;
            destinationOperand = std::make_unique<RegOperand>(registers.getReg(destinationReg).raw(), destinationReg);
        }
        else
        {
            destinationOperand = std::make_unique<MemOperand>(calculatingAddressRM(i, registers));
        }
        auto sourceOperand = std::make_unique<MemOperand>(registers.getReg(Register::RSP).raw() + 8);
        auto RSPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RSP).raw(), Register::RSP);
        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));
        i->setRSPOperand(std::move(RSPOperand));
        return;
    }

    if(core.type == TypeofInstruction::NOT)
    {
        if(rm.mod == 0b11)
        {
            // register operand as destination, immediate(1) as source for infrastructure compatibility
        Register dest_reg = core.rmReg;
        
            auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(dest_reg).raw(), dest_reg);

            i->setDestinationOperand(std::move(destinationOperand));

        }
        else
        {
            // memory operand as destination, immediate(1) as source for infrastructure compatibility
            uint64_t address = calculatingAddressRM(i, registers);
            auto destinationOperand = std::make_unique<MemOperand>(address);

            i->setDestinationOperand(std::move(destinationOperand));

        }
        return;

    }

    if(core.type == TypeofInstruction::JMP)
    {
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);

        if(rm.mod == 0b11)
        {
            Register sourceReg = core.rmReg;

            auto sourceOperand = std::make_unique<RegOperand>(registers.getReg(sourceReg).raw(), sourceReg);

            i->setSourceOperand(std::move(sourceOperand));
            i->setDestinationOperand(std::move(destinationOperand));
            flags.regToReg = true; // set the regToReg flag to true since this is a register to register operation


        }
        else
        {
            uint64_t address = calculatingAddressRM(i, registers);

            auto sourceOperand = std::make_unique<MemOperand>(address);

            i->setSourceOperand(std::move(sourceOperand));
            i->setDestinationOperand(std::move(destinationOperand));
            flags.memToReg = true; // set the memToReg flag to true since this is a memory to register operation

        }

        return;
    }

    if(core.type == TypeofInstruction::CALL)
    {
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);

        if(rm.mod == 0b11)
        {
            Register sourceReg = core.rmReg;

            auto sourceOperand = std::make_unique<RegOperand>(registers.getReg(sourceReg).raw(), sourceReg);

            i->setSourceOperand(std::move(sourceOperand));
            i->setDestinationOperand(std::move(destinationOperand));
            flags.regToReg = true; // set the regToReg flag to true since this is a register to register operation
        }
        else
        {
            uint64_t address = calculatingAddressRM(i, registers);

            auto sourceOperand = std::make_unique<MemOperand>(address);

            i->setSourceOperand(std::move(sourceOperand));
            i->setDestinationOperand(std::move(destinationOperand));
            flags.memToReg = true; // set the memToReg flag to true since this is a memory to register operation
        }

        auto auxOperand = std::make_unique<MemOperand>(registers.getReg(Register::RSP).raw() - 8);
        i->setAuxOperand(std::move(auxOperand));
        auto RSPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RSP).raw(), Register::RSP);
        i->setRSPOperand(std::move(RSPOperand));
        return;
    }
    


    auto sourceOperand = std::make_unique<ImmediateOperand>(core.value);
    if (rm.mod == 0b11)
    {
        // register operand as destination, immediate(1) as source for infrastructure compatibility
        Register dest_reg = core.rmReg;
       
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(dest_reg).raw(), dest_reg);

        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));
    }
    else
    {
        // memory operand as destination, immediate(1) as source for infrastructure compatibility
        uint64_t address = calculatingAddressRM(i, registers);
        auto destinationOperand = std::make_unique<MemOperand>(address);

        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));
    }
}

void fetchM_ACC(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    r_m rm = core.rm;

    auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(Register::RAX).raw(), Register::RAX);
    auto auxOperand = std::make_unique<RegOperand>(registers.getReg(Register::RDX).raw(), Register::RDX);
    if (rm.mod == 0b11)
    {
        // register operand as source
        Register src_reg = core.rmReg;
       
        auto sourceOperand = std::make_unique<RegOperand>(registers.getReg(src_reg).raw(), src_reg);

        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));
        i->setAuxOperand(std::move(auxOperand));
    }
    else
    {
        // memory operand as destination, immediate(1) as source for infrastructure compatibility
        uint64_t address = calculatingAddressRM(i, registers);
        auto sourceOperand = std::make_unique<MemOperand>(address);

        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));
        i->setAuxOperand(std::move(auxOperand));
    }

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));
}

void fetchRMI(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    r_m rm = core.rm;

    // IMUL reg, r/m, imm (RMI mode): the destination is ALWAYS the ModRM.reg register,
    // the source is the r/m operand (register or memory), the immediate is stored in
    // core.value and used by the ALU through auxValue.
    Register dest_reg = core.regReg;

    auto auxOperand =  std::make_unique<ImmediateOperand>(core.value);
    i->setAuxOperand(std::move(auxOperand));

    if (rm.mod == 0b11)
    {
        Register src_reg = core.rmReg;

        auto sourceOperand = std::make_unique<RegOperand>(registers.getReg(src_reg).raw(), src_reg);
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(dest_reg).raw(), dest_reg);

        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));
    }
    else
    {
        uint64_t address = calculatingAddressRM(i, registers);

        auto sourceOperand = std::make_unique<MemOperand>(address);
        auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(dest_reg).raw(), dest_reg);

        i->setSourceOperand(std::move(sourceOperand));
        i->setDestinationOperand(std::move(destinationOperand));
    }

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));

    
}

void fetchD(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    InstructionFlags& flags = i->getFlags();

    flags.regToReg = true; // set the regToReg flag to true since this is a register to register operation
    // operand constructors for source and destination operands

    // the source is an immediate value and the destination is a register
    auto sourceOperand = std::make_unique<ImmediateOperand>(core.value);
    auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);

    if(core.type == TypeofInstruction::Jcc && core.opcode == 0xE3)
    {
        auto auxOperand = std::make_unique<RegOperand>(registers.getReg(Register::RCX).raw(), Register::RCX);
        i->setAuxOperand(std::move(auxOperand));
    }
    if(core.type == TypeofInstruction::CALL)
    {
        auto auxOperand = std::make_unique<MemOperand>(registers.getReg(Register::RSP).raw() - 8);
        i->setAuxOperand(std::move(auxOperand));
        auto RSPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RSP).raw(), Register::RSP);
        i->setRSPOperand(std::move(RSPOperand));
    }

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));

    i->setSourceOperand(std::move(sourceOperand));
    i->setDestinationOperand(std::move(destinationOperand));
}

void fetchZ0(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    InstructionFlags& flags = i->getFlags();

    flags.memToReg = true; 
    // operand constructors for source and destination operands

    // the source is an immediate value and the destination is a register
    auto sourceOperand = std::make_unique<MemOperand>(registers.getReg(Register::RSP).raw());
    auto destinationOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);


    auto RSPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RSP).raw(), Register::RSP);
    i->setRSPOperand(std::move(RSPOperand));

    auto RIPOperand = std::make_unique<RegOperand>(registers.getReg(Register::RIP).raw(), Register::RIP);
    i->setRIPOperand(std::move(RIPOperand));

    i->setSourceOperand(std::move(sourceOperand));
    i->setDestinationOperand(std::move(destinationOperand));
}


uint64_t calculatingAddressRM(Instruction* i, RegisterFile& registers)
{
    InstructionCore& core = i->getCore();
    InstructionFlags& flags = i->getFlags();
    // getting the r/m byte
    r_m rm = core.rm;

    // getting the displacement
    uint64_t displacement = core.displacement;

    // getting the SIB byte
    SIB sib = core.sib;

    // if there is no SIB
    if (!flags.hasSIB)
    {
        if (rm.r_m == 0b101 && rm.mod == 0b00)
        {
            // calculation of the address with  RIP displacement
            return AddressCalculator::RIPRelativeAddressing(core.nextRip, static_cast<uint32_t>(displacement));
        }

        // destination adress is in the register
        return AddressCalculator::indirectAddressing(registers, core.rmReg) + displacement;
    }

    // calculation of the address with SIB
    Register base = core.baseReg;
    Register index = core.indexReg;
    uint64_t address = 0;

    // if the base is 0b101 and the index is 0b100, there is no index and base is 32 bit displacement
    if (sib.base == 0b101 && sib.index == 0b100 && rm.mod == 0b00)
    {
        address = core.SIBdisplacement;
    }
    // if the base is 0b101 and the index is not 0b100, base(displacement), index and scale addressing
    else if (sib.base == 0b101 && sib.index != 0b100 && rm.mod == 0b00)
    {
        address = core.SIBdisplacement + AddressCalculator::BaseScaleAddressing(registers, index, sib.scale);
    }
    // if the base is not 0b101 and the index is 0b100, normal base addressing
    else if (sib.base != 0b101 && sib.index == 0b100)
    {
        address = AddressCalculator::BaseAddressing(registers, base);
    }
    // if the base is not 0b101 and the index is not 0b100, base, index and scale addressing
    else
    {
        address += AddressCalculator::BaseIndexScaleAddressing(registers, base, index, sib.scale);
    }

    // if the mod is 0b01 or 0b10, there is a displacement to add
    if (rm.mod == 0b01 || rm.mod == 0b10)
    {
        address += displacement;
    }

    return address;
}

} // namespace operandFetch

void Operand::setSize(uint8_t s)
{
    if (s == 8 || s == 16 || s == 32 || s == 64 )
    {
        this->size = s;
    }
    else
    {
        throw std::invalid_argument("Invalid size. Size must be 1, 2, 4, or 8 bytes.");
    }
}
