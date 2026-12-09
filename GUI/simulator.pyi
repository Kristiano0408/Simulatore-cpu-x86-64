"""
Bindings PyBind11 per il simulatore x86-64
"""
from __future__ import annotations
import collections.abc
import typing
__all__: list[str] = ['ADC', 'ADD', 'AF', 'ALU', 'AddressInfo', 'AddressingMode', 'Bus', 'CF', 'CMP', 'CPU', 'CU', 'CacheDataLogEntry', 'CacheLevel', 'CacheLevelStats', 'CacheLevelType', 'CacheLine', 'CacheManager', 'CacheReplacementPolicy', 'CacheRequest', 'CacheSet', 'CacheStorage', 'CacheWritePolicy', 'Clock', 'ComponentType', 'DEC', 'DecodeOperandFetchBuffer', 'DecodeStage', 'DummyRegister', 'EMPTY', 'EmptyOperand', 'ErrorType', 'Error_Event_Info', 'EventLog', 'EventType', 'ExecuteMemoryBuffer', 'ExecuteStage', 'FD', 'FLUSHED', 'FetchDecodeBuffer', 'FetchStage', 'FlagReg', 'Flagbit', 'GlobalCacheStats', 'I', 'IMMEDIATE_TO_ACCUMULATOR', 'IMMEDIATE_TO_MEMORY', 'IMMEDIATE_TO_REGISTER', 'INC', 'ImmediateOperand', 'Instruction', 'InstructionCore', 'InstructionDataTransferMode', 'InstructionFlags', 'InstructionInfo', 'LogEntry', 'M', 'MEMORY_DONE', 'MEMORY_TO_MEMORY', 'MEMORY_TO_REGISTER', 'MI', 'MOV', 'MR', 'MemOperand', 'Memory', 'MemoryDataLogEntry', 'MemoryScheduler', 'MemoryStage', 'MemoryWriteBackBuffer', 'NEG', 'OF', 'OI', 'Operand', 'OperandDataLogEntry', 'OperandFetchExecuteBuffer', 'OperandFetchStage', 'OperandType', 'PF', 'PendingRequest', 'Pipeline', 'R10', 'R11', 'R12', 'R13', 'R14', 'R15', 'R8', 'R9', 'RAX', 'RBP', 'RBX', 'RCX', 'RDI', 'RDX', 'READY', 'REGISTER_TO_MEMORY', 'REGISTER_TO_REGISTER', 'RIP', 'RM', 'RSI', 'RSP', 'R_M', 'Reg', 'RegOperand', 'Register', 'RegisterFile', 'RequestState', 'RequestType', 'Result', 'SBB', 'SF', 'SIB', 'STALLED', 'SUB', 'Stage', 'Stats', 'TD', 'TypeofData', 'WAITING_DEST_OPERAND', 'WAITING_MEMORY', 'WAITING_SRC_OPERAND', 'WriteBackStage', 'ZF', 'stageStatus', 'temporaryValues', 'typeofInstruction']
class R_M:
    def __init__(self) -> None:
        ...
    @property
    def byte_r_m(self) -> bytes:
        ...
    @property
    def mod(self) -> int:
        ...
    @mod.setter
    def mod(self, arg1: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def r_m(self) -> int:
        ...
    @r_m.setter
    def r_m(self, arg1: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def reg(self) -> int:
        ...
    @reg.setter
    def reg(self, arg1: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
class SIB:
    def __init__(self) -> None:
        ...
    @property
    def base(self) -> int:
        ...
    @base.setter
    def base(self, arg1: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def byte_sib(self) -> bytes:
        ...
    @property
    def index(self) -> int:
        ...
    @index.setter
    def index(self, arg1: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def scale(self) -> int:
        ...
    @scale.setter
    def scale(self, arg1: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
class InstructionInfo:
    description: str
    hasDisplacement: bool
    hasImmediate: bool
    hasModRM: bool
    hasSIB: bool
    rex: bool
    rex_w_sensitive: bool
    def __init__(self) -> None:
        ...
    @property
    def additionalBytes(self) -> int:
        ...
    @additionalBytes.setter
    def additionalBytes(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def bit_extension(self) -> int:
        ...
    @bit_extension.setter
    def bit_extension(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def dest_operand_length(self) -> int:
        ...
    @dest_operand_length.setter
    def dest_operand_length(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def immediateLength(self) -> int:
        ...
    @immediateLength.setter
    def immediateLength(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def instruction(self) -> bytearray:
        ...
    @property
    def instructionId(self) -> int:
        ...
    @instructionId.setter
    def instructionId(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def numOperands(self) -> int:
        ...
    @numOperands.setter
    def numOperands(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def opcode(self) -> int:
        ...
    @opcode.setter
    def opcode(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def opcodeLength(self) -> int:
        ...
    @opcodeLength.setter
    def opcodeLength(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def prefix(self) -> typing.Annotated[list[int], "FixedSize(4)"]:
        ...
    @property
    def prefixCount(self) -> int:
        ...
    @prefixCount.setter
    def prefixCount(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def rexprefix(self) -> int:
        ...
    @rexprefix.setter
    def rexprefix(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def src_operand_length(self) -> int:
        ...
    @src_operand_length.setter
    def src_operand_length(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def totalLength(self) -> int:
        ...
    @totalLength.setter
    def totalLength(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
class typeofInstruction:
    """
    Members:
    
      ADD
    
      MOV
    
      SUB
    
      ADC
    
      SBB
    
      INC
    
      DEC
    
      NEG
    
      CMP
    """
    ADC: typing.ClassVar[typeofInstruction]
    ADD: typing.ClassVar[typeofInstruction]
    CMP: typing.ClassVar[typeofInstruction]
    DEC: typing.ClassVar[typeofInstruction]
    INC: typing.ClassVar[typeofInstruction]
    MOV: typing.ClassVar[typeofInstruction]
    NEG: typing.ClassVar[typeofInstruction]
    SBB: typing.ClassVar[typeofInstruction]
    SUB: typing.ClassVar[typeofInstruction]
    __members__: typing.ClassVar[dict[str, typeofInstruction]]
    @typing.overload
    def __eq__(self, other: typeofInstruction) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: typeofInstruction) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class AddressingMode:
    """
    Members:
    
      I
    
      OI
    
      MI
    
      MR
    
      RM
    
      FD
    
      TD
    
      M
    """
    FD: typing.ClassVar[AddressingMode]
    I: typing.ClassVar[AddressingMode]
    M: typing.ClassVar[AddressingMode]
    MI: typing.ClassVar[AddressingMode]
    MR: typing.ClassVar[AddressingMode]
    OI: typing.ClassVar[AddressingMode]
    RM: typing.ClassVar[AddressingMode]
    TD: typing.ClassVar[AddressingMode]
    __members__: typing.ClassVar[dict[str, AddressingMode]]
    @typing.overload
    def __eq__(self, other: AddressingMode) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: AddressingMode) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class stageStatus:
    """
    Members:
    
      READY
    
      STALLED
    
      MEMORY_DONE
    
      WAITING_MEMORY
    
      WAITING_SRC_OPERAND
    
      WAITING_DEST_OPERAND
    
      FLUSHED
    
      EMPTY
    """
    EMPTY: typing.ClassVar[stageStatus]
    FLUSHED: typing.ClassVar[stageStatus]
    MEMORY_DONE: typing.ClassVar[stageStatus]
    READY: typing.ClassVar[stageStatus]
    STALLED: typing.ClassVar[stageStatus]
    WAITING_DEST_OPERAND: typing.ClassVar[stageStatus]
    WAITING_MEMORY: typing.ClassVar[stageStatus]
    WAITING_SRC_OPERAND: typing.ClassVar[stageStatus]
    __members__: typing.ClassVar[dict[str, stageStatus]]
    @typing.overload
    def __eq__(self, other: stageStatus) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: stageStatus) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class temporaryValues:
    AF: bool
    CF: bool
    OF: bool
    PF: bool
    SF: bool
    ZF: bool
    def __init__(self) -> None:
        ...
    @property
    def destValue(self) -> int:
        ...
    @destValue.setter
    def destValue(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def resultValue(self) -> int:
        ...
    @resultValue.setter
    def resultValue(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def srcValue(self) -> int:
        ...
    @srcValue.setter
    def srcValue(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
class ComponentType:
    """
    Members:
    
      CACHE
    
      CACHE_L1
    
      CACHE_L2
    
      CACHE_L3
    
      RAM
    
      OPERAND
    
      ALU_enum
    
      FPU
    
      UNKNOWN
    """
    ALU_enum: typing.ClassVar[ComponentType]
    CACHE: typing.ClassVar[ComponentType]
    CACHE_L1: typing.ClassVar[ComponentType]
    CACHE_L2: typing.ClassVar[ComponentType]
    CACHE_L3: typing.ClassVar[ComponentType]
    FPU: typing.ClassVar[ComponentType]
    OPERAND: typing.ClassVar[ComponentType]
    RAM: typing.ClassVar[ComponentType]
    UNKNOWN: typing.ClassVar[ComponentType]
    __members__: typing.ClassVar[dict[str, ComponentType]]
    @typing.overload
    def __eq__(self, other: ComponentType) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: ComponentType) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class ErrorType:
    """
    Members:
    
      NONE
    
      INVALID_ADDRESS
    
      INVALID_SIZE
    
      OUT_OF_BOUNDS
    
      LINE_NOT_FOUND
    
      WRITE_FAIL
    
      READ_FAIL
    
      UNKNOWN
    
      WAITING_MEMORY
    """
    INVALID_ADDRESS: typing.ClassVar[ErrorType]
    INVALID_SIZE: typing.ClassVar[ErrorType]
    LINE_NOT_FOUND: typing.ClassVar[ErrorType]
    NONE: typing.ClassVar[ErrorType]
    OUT_OF_BOUNDS: typing.ClassVar[ErrorType]
    READ_FAIL: typing.ClassVar[ErrorType]
    UNKNOWN: typing.ClassVar[ErrorType]
    WAITING_MEMORY: typing.ClassVar[ErrorType]
    WRITE_FAIL: typing.ClassVar[ErrorType]
    __members__: typing.ClassVar[dict[str, ErrorType]]
    @typing.overload
    def __eq__(self, other: ErrorType) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: ErrorType) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class EventType:
    """
    Members:
    
      NONE
    
      CACHE_HIT
    
      CACHE_MISS
    
      RAM_ACCESS
    
      ERROR
    
      CACHE_READ
    
      CACHE_WRITE
    
      CACHE_EVICT
    
      CACHE_FILL
    
      CACHE_READ_ERROR
    
      CACHE_WRITE_ERROR
    
      RAM_READ_ERROR
    
      RAM_WRITE_ERROR
    
      OPERAND_SET_VALUE
    
      OPERAND_GET_VALUE
    """
    CACHE_EVICT: typing.ClassVar[EventType]
    CACHE_FILL: typing.ClassVar[EventType]
    CACHE_HIT: typing.ClassVar[EventType]
    CACHE_MISS: typing.ClassVar[EventType]
    CACHE_READ: typing.ClassVar[EventType]
    CACHE_READ_ERROR: typing.ClassVar[EventType]
    CACHE_WRITE: typing.ClassVar[EventType]
    CACHE_WRITE_ERROR: typing.ClassVar[EventType]
    ERROR: typing.ClassVar[EventType]
    NONE: typing.ClassVar[EventType]
    OPERAND_GET_VALUE: typing.ClassVar[EventType]
    OPERAND_SET_VALUE: typing.ClassVar[EventType]
    RAM_ACCESS: typing.ClassVar[EventType]
    RAM_READ_ERROR: typing.ClassVar[EventType]
    RAM_WRITE_ERROR: typing.ClassVar[EventType]
    __members__: typing.ClassVar[dict[str, EventType]]
    @typing.overload
    def __eq__(self, other: EventType) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: EventType) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class Error_Event_Info:
    error: ErrorType
    event: EventType
    source: ComponentType
    def __init__(self) -> None:
        ...
class Result:
    errorInfo: Error_Event_Info
    success: bool
    def __init__(self) -> None:
        ...
class CPU:
    def cpuReset(self) -> None:
        ...
    def cpuStart(self) -> None:
        ...
    def cpuStep(self) -> None:
        ...
    def getALU(self) -> ALU:
        ...
    def getCacheManager(self) -> CacheManager:
        ...
    def getControlUnit(self) -> CU:
        ...
    def getInstructionIdCounter(self) -> int:
        ...
    def getPipeline(self) -> Pipeline:
        ...
    def getRegisters(self) -> RegisterFile:
        ...
    def incrementInstructionIdCounter(self) -> None:
        ...
class Register:
    """
    Members:
    
      RAX
    
      RBX
    
      RCX
    
      RDX
    
      RSI
    
      RDI
    
      RSP
    
      RBP
    
      R8
    
      R9
    
      R10
    
      R11
    
      R12
    
      R13
    
      R14
    
      R15
    
      RIP
    
      DummyRegister
    """
    DummyRegister: typing.ClassVar[Register]
    R10: typing.ClassVar[Register]
    R11: typing.ClassVar[Register]
    R12: typing.ClassVar[Register]
    R13: typing.ClassVar[Register]
    R14: typing.ClassVar[Register]
    R15: typing.ClassVar[Register]
    R8: typing.ClassVar[Register]
    R9: typing.ClassVar[Register]
    RAX: typing.ClassVar[Register]
    RBP: typing.ClassVar[Register]
    RBX: typing.ClassVar[Register]
    RCX: typing.ClassVar[Register]
    RDI: typing.ClassVar[Register]
    RDX: typing.ClassVar[Register]
    RIP: typing.ClassVar[Register]
    RSI: typing.ClassVar[Register]
    RSP: typing.ClassVar[Register]
    __members__: typing.ClassVar[dict[str, Register]]
    @typing.overload
    def __eq__(self, other: Register) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: Register) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class Flagbit:
    """
    Members:
    
      CF
    
      PF
    
      AF
    
      ZF
    
      SF
    
      OF
    """
    AF: typing.ClassVar[Flagbit]
    CF: typing.ClassVar[Flagbit]
    OF: typing.ClassVar[Flagbit]
    PF: typing.ClassVar[Flagbit]
    SF: typing.ClassVar[Flagbit]
    ZF: typing.ClassVar[Flagbit]
    __members__: typing.ClassVar[dict[str, Flagbit]]
    @typing.overload
    def __eq__(self, other: Flagbit) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: Flagbit) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class Reg:
    @typing.overload
    def __init__(self) -> None:
        ...
    @typing.overload
    def __init__(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    def __repr__(self) -> str:
        ...
    def raw(self) -> int:
        ...
    def raw_const(self) -> int:
        ...
    def setRaw(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
class FlagReg(Reg):
    def __init__(self) -> None:
        ...
    def getFlag(self, arg0: Flagbit) -> bool:
        ...
    def setFlag(self, arg0: Flagbit, arg1: bool) -> None:
        ...
class RegisterFile:
    def __init__(self) -> None:
        ...
    def getFlags(self) -> FlagReg:
        ...
    def getReg(self, arg0: Register) -> Reg:
        ...
    def printRegisters(self) -> None:
        ...
    def reset(self) -> None:
        ...
class CacheLine:
    def __init__(self) -> None:
        ...
    @property
    def data(self) -> list[int]:
        ...
    @property
    def dirty(self) -> bool:
        ...
    @property
    def lastAccessTime(self) -> int:
        ...
    @property
    def tag(self) -> int:
        ...
    @property
    def valid(self) -> bool:
        ...
class CacheSet:
    def __init__(self) -> None:
        ...
    @property
    def lines(self) -> list[CacheLine]:
        ...
    @property
    def setIndex(self) -> int:
        ...
class RequestState:
    """
    Members:
    
      IDLE
    
      WAITING_LATENCY
    
      PROCESSING
    
      DONE
    
      HIT_READY
    
      MISS_PENDING
    """
    DONE: typing.ClassVar[RequestState]
    HIT_READY: typing.ClassVar[RequestState]
    IDLE: typing.ClassVar[RequestState]
    MISS_PENDING: typing.ClassVar[RequestState]
    PROCESSING: typing.ClassVar[RequestState]
    WAITING_LATENCY: typing.ClassVar[RequestState]
    __members__: typing.ClassVar[dict[str, RequestState]]
    @typing.overload
    def __eq__(self, other: RequestState) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: RequestState) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class RequestType:
    """
    Members:
    
      READ
    
      READ_MEMORY_FOR_WRITE_MISS
    
      WRITE
    
      FILL
    
      READ_AFTER_FILL
    
      WRITE_AFTER_FILL
    
      PREFETCH
    
      NONE
    
      WRITE_BACK
    """
    FILL: typing.ClassVar[RequestType]
    NONE: typing.ClassVar[RequestType]
    PREFETCH: typing.ClassVar[RequestType]
    READ: typing.ClassVar[RequestType]
    READ_AFTER_FILL: typing.ClassVar[RequestType]
    READ_MEMORY_FOR_WRITE_MISS: typing.ClassVar[RequestType]
    WRITE: typing.ClassVar[RequestType]
    WRITE_AFTER_FILL: typing.ClassVar[RequestType]
    WRITE_BACK: typing.ClassVar[RequestType]
    __members__: typing.ClassVar[dict[str, RequestType]]
    @typing.overload
    def __eq__(self, other: RequestType) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: RequestType) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class TypeofData:
    """
    Members:
    
      UINT8_T
    
      UINT16_T
    
      UINT32_T
    
      UINT64_T
    
      ARRAY_16B
    
      ARRAY_64B
    
      ARRAY_128B
    
      UNKNOWN
    """
    ARRAY_128B: typing.ClassVar[TypeofData]
    ARRAY_16B: typing.ClassVar[TypeofData]
    ARRAY_64B: typing.ClassVar[TypeofData]
    UINT16_T: typing.ClassVar[TypeofData]
    UINT32_T: typing.ClassVar[TypeofData]
    UINT64_T: typing.ClassVar[TypeofData]
    UINT8_T: typing.ClassVar[TypeofData]
    UNKNOWN: typing.ClassVar[TypeofData]
    __members__: typing.ClassVar[dict[str, TypeofData]]
    @typing.overload
    def __eq__(self, other: TypeofData) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: TypeofData) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class CacheLevelType:
    """
    Members:
    
      L1I
    
      L1D
    
      L2
    
      L3
    """
    L1D: typing.ClassVar[CacheLevelType]
    L1I: typing.ClassVar[CacheLevelType]
    L2: typing.ClassVar[CacheLevelType]
    L3: typing.ClassVar[CacheLevelType]
    __members__: typing.ClassVar[dict[str, CacheLevelType]]
    @typing.overload
    def __eq__(self, other: CacheLevelType) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: CacheLevelType) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class CacheReplacementPolicy:
    """
    Members:
    
      LRU
    
      PLRU
    
      RANDOM
    
      NONE
    """
    LRU: typing.ClassVar[CacheReplacementPolicy]
    NONE: typing.ClassVar[CacheReplacementPolicy]
    PLRU: typing.ClassVar[CacheReplacementPolicy]
    RANDOM: typing.ClassVar[CacheReplacementPolicy]
    __members__: typing.ClassVar[dict[str, CacheReplacementPolicy]]
    @typing.overload
    def __eq__(self, other: CacheReplacementPolicy) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: CacheReplacementPolicy) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class CacheWritePolicy:
    """
    Members:
    
      WRITE_BACK_NO_ALLOCATE
    
      WRITE_THROUGH_NO_ALLOCATE
    
      WRITE_THROUGH_ALLOCATE
    
      WRITE_BACK_ALLOCATE
    
      NONE
    """
    NONE: typing.ClassVar[CacheWritePolicy]
    WRITE_BACK_ALLOCATE: typing.ClassVar[CacheWritePolicy]
    WRITE_BACK_NO_ALLOCATE: typing.ClassVar[CacheWritePolicy]
    WRITE_THROUGH_ALLOCATE: typing.ClassVar[CacheWritePolicy]
    WRITE_THROUGH_NO_ALLOCATE: typing.ClassVar[CacheWritePolicy]
    __members__: typing.ClassVar[dict[str, CacheWritePolicy]]
    @typing.overload
    def __eq__(self, other: CacheWritePolicy) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: CacheWritePolicy) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class CacheRequest:
    def __init__(self) -> None:
        ...
    @property
    def address(self) -> int:
        ...
    @property
    def data(self) -> list[int]:
        ...
    @property
    def dataType(self) -> TypeofData:
        ...
    @property
    def isWrite(self) -> bool:
        ...
    @property
    def requestId(self) -> int:
        ...
    @property
    def type(self) -> RequestType:
        ...
class PendingRequest:
    def __init__(self) -> None:
        ...
    @property
    def CacheLine(self) -> CacheLine:
        ...
    @property
    def remainingLatency(self) -> int:
        ...
    @property
    def request(self) -> CacheRequest:
        ...
    @property
    def requestState(self) -> RequestState:
        ...
class CacheStorage:
    def getSet(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> CacheSet:
        ...
    def getSets(self) -> list[CacheSet]:
        ...
class CacheLevel:
    def getAssociativity(self) -> int:
        ...
    def getCacheLevelType(self) -> CacheLevelType:
        ...
    def getNumSets(self) -> int:
        ...
    def getPendingRequests(self) -> list[PendingRequest]:
        ...
    def getReplacementPolicyType(self) -> CacheReplacementPolicy:
        ...
    def getStorage(self) -> CacheStorage:
        ...
    def getWritePolicyType(self) -> CacheWritePolicy:
        ...
    def setReplacementPolicy(self, arg0: CacheReplacementPolicy) -> None:
        ...
    def setWritePolicy(self, arg0: CacheWritePolicy) -> None:
        ...
class MemoryScheduler:
    def getPendingRequests(self) -> list[PendingRequest]:
        ...
class CacheManager:
    def flushAllCaches(self) -> None:
        ...
    def getL1DCache(self) -> CacheLevel:
        ...
    def getL1DRequestQueue(self) -> list[PendingRequest]:
        ...
    def getL1ICache(self) -> CacheLevel:
        ...
    def getL1RequestQueue(self) -> list[PendingRequest]:
        ...
    def getL2Cache(self) -> CacheLevel:
        ...
    def getL2RequestQueue(self) -> list[PendingRequest]:
        ...
    def getL3Cache(self) -> CacheLevel:
        ...
    def getL3RequestQueue(self) -> list[PendingRequest]:
        ...
    def getMemoryRequestQueue(self) -> list[PendingRequest]:
        ...
    def getMemoryScheduler(self) -> MemoryScheduler:
        ...
class Stage:
    def getStatus(self) -> stageStatus:
        ...
    def isInstructionEmpty(self, arg0: Instruction) -> bool:
        ...
    def isStageReady(self) -> bool:
        ...
class FetchStage(Stage):
    def __init__(self) -> None:
        ...
    def getCurrentInstructionInfo(self) -> InstructionInfo:
        ...
class DecodeStage(Stage):
    def __init__(self) -> None:
        ...
    def getInstructionToDecode(self) -> InstructionInfo:
        ...
    def peekInstruction(self) -> Instruction:
        ...
class OperandFetchStage(Stage):
    def __init__(self) -> None:
        ...
    def peekInstruction(self) -> Instruction:
        ...
class ExecuteStage(Stage):
    def __init__(self) -> None:
        ...
    def peekInstruction(self) -> Instruction:
        ...
class MemoryStage(Stage):
    def __init__(self) -> None:
        ...
    def peekInstruction(self) -> Instruction:
        ...
class WriteBackStage(Stage):
    def __init__(self) -> None:
        ...
    def peekInstruction(self) -> Instruction:
        ...
class FetchDecodeBuffer:
    flushed: bool
    instructionInfo: InstructionInfo
    stalled: bool
    valid: bool
class DecodeOperandFetchBuffer:
    flushed: bool
    stalled: bool
    valid: bool
    def peekInstruction(self) -> Instruction:
        ...
class OperandFetchExecuteBuffer:
    flushed: bool
    stalled: bool
    valid: bool
    def peekInstruction(self) -> Instruction:
        ...
class ExecuteMemoryBuffer:
    flushed: bool
    stalled: bool
    valid: bool
    def peekInstruction(self) -> Instruction:
        ...
class MemoryWriteBackBuffer:
    flushed: bool
    stalled: bool
    valid: bool
    def peekInstruction(self) -> Instruction:
        ...
class Pipeline:
    def execute_operation(self) -> None:
        ...
    def getDecodeOperandFetchBuffer(self) -> DecodeOperandFetchBuffer:
        ...
    def getDecodeStage(self) -> DecodeStage:
        ...
    def getExecuteMemoryBuffer(self) -> ExecuteMemoryBuffer:
        ...
    def getExecuteStage(self) -> ExecuteStage:
        ...
    def getFetchDecodeBuffer(self) -> FetchDecodeBuffer:
        ...
    def getFetchStage(self) -> FetchStage:
        ...
    def getMemoryStage(self) -> MemoryStage:
        ...
    def getMemoryWriteBackBuffer(self) -> MemoryWriteBackBuffer:
        ...
    def getOperandFetchExecuteBuffer(self) -> OperandFetchExecuteBuffer:
        ...
    def getOperandFetchStage(self) -> OperandFetchStage:
        ...
    def getWriteBackStage(self) -> WriteBackStage:
        ...
class InstructionCore:
    @property
    def InstructionId(self) -> int:
        ...
    @property
    def value(self) -> int:
        ...
class InstructionDataTransferMode:
    """
    Members:
    
      REGISTER_TO_REGISTER
    
      REGISTER_TO_MEMORY
    
      MEMORY_TO_REGISTER
    
      IMMEDIATE_TO_REGISTER
    
      IMMEDIATE_TO_ACCUMULATOR
    
      IMMEDIATE_TO_MEMORY
    
      MEMORY_TO_MEMORY
    """
    IMMEDIATE_TO_ACCUMULATOR: typing.ClassVar[InstructionDataTransferMode]
    IMMEDIATE_TO_MEMORY: typing.ClassVar[InstructionDataTransferMode]
    IMMEDIATE_TO_REGISTER: typing.ClassVar[InstructionDataTransferMode]
    MEMORY_TO_MEMORY: typing.ClassVar[InstructionDataTransferMode]
    MEMORY_TO_REGISTER: typing.ClassVar[InstructionDataTransferMode]
    REGISTER_TO_MEMORY: typing.ClassVar[InstructionDataTransferMode]
    REGISTER_TO_REGISTER: typing.ClassVar[InstructionDataTransferMode]
    __members__: typing.ClassVar[dict[str, InstructionDataTransferMode]]
    @typing.overload
    def __eq__(self, other: InstructionDataTransferMode) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: InstructionDataTransferMode) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class InstructionFlags:
    @property
    def dataTransferMode(self) -> InstructionDataTransferMode:
        ...
    @property
    def hasDisplacement(self) -> int:
        ...
    @property
    def hasImmediate(self) -> int:
        ...
    @property
    def hasModRM(self) -> int:
        ...
    @property
    def hasSIB(self) -> int:
        ...
    @property
    def isRex(self) -> int:
        ...
    @property
    def isWaitingForDestValue(self) -> int:
        ...
    @property
    def isWaitingForSrcValue(self) -> int:
        ...
    @property
    def memToReg(self) -> int:
        ...
    @property
    def regToMem(self) -> int:
        ...
    @property
    def regToReg(self) -> int:
        ...
class Instruction:
    def calculating_number_of_bits(self) -> None:
        ...
    def getCore(self) -> InstructionCore:
        ...
    def getDestinationOperand(self) -> Operand:
        ...
    def getFlags(self) -> InstructionFlags:
        ...
    def getSourceOperand(self) -> Operand:
        ...
    def getTemporaryValues(self) -> temporaryValues:
        ...
class OperandType:
    """
    Members:
    
      REGISTER
    
      MEMORY
    
      IMMEDIATE
    
      NONE
    """
    IMMEDIATE: typing.ClassVar[OperandType]
    MEMORY: typing.ClassVar[OperandType]
    NONE: typing.ClassVar[OperandType]
    REGISTER: typing.ClassVar[OperandType]
    __members__: typing.ClassVar[dict[str, OperandType]]
    @typing.overload
    def __eq__(self, other: OperandType) -> bool:
        ...
    @typing.overload
    def __eq__(self, other: typing.Any) -> bool:
        ...
    def __getstate__(self) -> int:
        ...
    def __hash__(self) -> int:
        ...
    def __index__(self) -> int:
        ...
    def __init__(self, value: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __int__(self) -> int:
        ...
    @typing.overload
    def __ne__(self, other: OperandType) -> bool:
        ...
    @typing.overload
    def __ne__(self, other: typing.Any) -> bool:
        ...
    def __repr__(self) -> str:
        ...
    def __setstate__(self, state: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def __str__(self) -> str:
        ...
    @property
    def name(self) -> str:
        ...
    @property
    def value(self) -> int:
        ...
class Operand:
    def getSize(self) -> int:
        ...
    def gettype(self) -> OperandType:
        ...
    def setSize(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    def setType(self, arg0: OperandType) -> None:
        ...
class EmptyOperand(Operand):
    def __init__(self) -> None:
        ...
class RegOperand(Operand):
    def __init__(self, arg0: typing.SupportsInt | typing.SupportsIndex, arg1: Register) -> None:
        ...
class MemOperand(Operand):
    def __init__(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
class ImmediateOperand(Operand):
    def __init__(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
class LogEntry:
    @property
    def result(self) -> Result:
        ...
    @property
    def timestamp(self) -> int:
        ...
class AddressInfo:
    def __init__(self, arg0: typing.SupportsInt | typing.SupportsIndex, arg1: typing.SupportsInt | typing.SupportsIndex, arg2: typing.SupportsInt | typing.SupportsIndex, arg3: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
    @property
    def address(self) -> int:
        ...
    @property
    def offset(self) -> int:
        ...
    @property
    def setIndex(self) -> int:
        ...
    @property
    def tag(self) -> int:
        ...
class CacheDataLogEntry:
    @property
    def addressInfo1(self) -> AddressInfo:
        ...
    @property
    def addressInfo2(self) -> AddressInfo:
        ...
    @property
    def line1(self) -> bytearray:
        ...
    @property
    def line2(self) -> bytearray:
        ...
    @property
    def logEntry(self) -> LogEntry:
        ...
class MemoryDataLogEntry:
    @property
    def addressLine(self) -> int:
        ...
    @property
    def lineData(self) -> bytearray:
        ...
    @property
    def logEntry(self) -> LogEntry:
        ...
class OperandDataLogEntry:
    @property
    def logEntry(self) -> LogEntry:
        ...
    @property
    def operandRegister(self) -> Register:
        ...
    @property
    def operandType(self) -> OperandType:
        ...
    @property
    def operandValue(self) -> int:
        ...
class EventLog:
    @staticmethod
    def getInstance() -> EventLog:
        ...
    def getCacheDataLogEntry(self) -> CacheDataLogEntry:
        ...
    def getCacheDataLogSize(self) -> int:
        ...
    def getGeneralLogEntry(self) -> LogEntry:
        ...
    def getGeneralLogSize(self) -> int:
        ...
    def getMemoryDataLogEntry(self) -> MemoryDataLogEntry:
        ...
    def getMemoryDataLogSize(self) -> int:
        ...
    def getOperandDataLogEntry(self) -> OperandDataLogEntry:
        ...
    def getOperandDataLogSize(self) -> int:
        ...
    def isLogEmpty(self) -> bool:
        ...
class CacheLevelStats:
    @property
    def cleanEvictions(self) -> int:
        ...
    @property
    def dirtyEvictions(self) -> int:
        ...
    @property
    def readHits(self) -> int:
        ...
    @property
    def readMisses(self) -> int:
        ...
    @property
    def totalAccesses(self) -> int:
        ...
    @property
    def totalEvictions(self) -> int:
        ...
    @property
    def totalHits(self) -> int:
        ...
    @property
    def totalMisses(self) -> int:
        ...
    @property
    def totalReads(self) -> int:
        ...
    @property
    def totalWrites(self) -> int:
        ...
    @property
    def writeHits(self) -> int:
        ...
    @property
    def writeMisses(self) -> int:
        ...
class GlobalCacheStats:
    @property
    def L1D(self) -> CacheLevelStats:
        ...
    @property
    def L1I(self) -> CacheLevelStats:
        ...
    @property
    def L2(self) -> CacheLevelStats:
        ...
    @property
    def L3(self) -> CacheLevelStats:
        ...
    @property
    def ramAccessesRead(self) -> int:
        ...
    @property
    def ramAccessesWrite(self) -> int:
        ...
    @property
    def totalAccesses(self) -> int:
        ...
    @property
    def totalHits(self) -> int:
        ...
    @property
    def totalMisses(self) -> int:
        ...
class Stats:
    @staticmethod
    def getInstance() -> Stats:
        ...
    def getGlobalCacheStats(self) -> GlobalCacheStats:
        ...
class ALU:
    pass
class CU:
    pass
class Clock:
    def __init__(self) -> None:
        ...
    def getCycles(self) -> int:
        ...
    def reset(self) -> None:
        ...
    def tick(self) -> None:
        ...
class Memory:
    def clear(self) -> None:
        ...
    def getData(self) -> list[int]:
        ...
    def getSize(self) -> int:
        ...
    def readByte(self, arg0: typing.SupportsInt | typing.SupportsIndex) -> int:
        ...
    def setData(self, arg0: collections.abc.Sequence[typing.SupportsInt | typing.SupportsIndex]) -> None:
        ...
    def setDataPartial(self, arg0: collections.abc.Sequence[typing.SupportsInt | typing.SupportsIndex], arg1: typing.SupportsInt | typing.SupportsIndex) -> None:
        ...
class Bus:
    def __init__(self) -> None:
        ...
    def getCPU(self) -> CPU:
        ...
    def getClock(self) -> Clock:
        ...
    def getMemory(self) -> Memory:
        ...
    def memoryReset(self) -> None:
        ...
    def resetClock(self) -> None:
        ...
    def tick(self) -> None:
        ...
ADC: typeofInstruction
ADD: typeofInstruction
AF: Flagbit
CF: Flagbit
CMP: typeofInstruction
DEC: typeofInstruction
DummyRegister: Register
EMPTY: stageStatus
FD: AddressingMode
FLUSHED: stageStatus
I: AddressingMode
IMMEDIATE_TO_ACCUMULATOR: InstructionDataTransferMode
IMMEDIATE_TO_MEMORY: InstructionDataTransferMode
IMMEDIATE_TO_REGISTER: InstructionDataTransferMode
INC: typeofInstruction
M: AddressingMode
MEMORY_DONE: stageStatus
MEMORY_TO_MEMORY: InstructionDataTransferMode
MEMORY_TO_REGISTER: InstructionDataTransferMode
MI: AddressingMode
MOV: typeofInstruction
MR: AddressingMode
NEG: typeofInstruction
OF: Flagbit
OI: AddressingMode
PF: Flagbit
R10: Register
R11: Register
R12: Register
R13: Register
R14: Register
R15: Register
R8: Register
R9: Register
RAX: Register
RBP: Register
RBX: Register
RCX: Register
RDI: Register
RDX: Register
READY: stageStatus
REGISTER_TO_MEMORY: InstructionDataTransferMode
REGISTER_TO_REGISTER: InstructionDataTransferMode
RIP: Register
RM: AddressingMode
RSI: Register
RSP: Register
SBB: typeofInstruction
SF: Flagbit
STALLED: stageStatus
SUB: typeofInstruction
TD: AddressingMode
WAITING_DEST_OPERAND: stageStatus
WAITING_MEMORY: stageStatus
WAITING_SRC_OPERAND: stageStatus
ZF: Flagbit
