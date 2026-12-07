#ifndef EVENT_LOG_HPP
#define EVENT_LOG_HPP


#include "helpers.hpp"
#include "device.hpp"
#include <vector>
#include <optional>
#include <any>


struct LogEntry {
    Result result; // Result of the event or error
    uint64_t timestamp; // Timestamp of the event or error

    LogEntry() : result{}, timestamp(0) {}
};

struct CacheDataLogEntry {
    LogEntry logEntry; // Log entry containing the result and timestamp
    LineData* line1{}; // Data of the first cache line
    LineData* line2{}; // Data of the second cache line (if applicable)
    AddressInfo addressInfo1; // Address information of the first cache line
    AddressInfo addressInfo2; // Address information of the second cache line (if applicable)

    CacheDataLogEntry() :  addressInfo1(0, 0, 0, 0), addressInfo2(0, 0, 0, 0) {}
};

struct MemoryDataLogEntry {
    LogEntry logEntry; // Log entry containing the result and timestamp
    LineData* lineData; // Data of the memory line
    uint64_t addressLine; // Address of the memory line
};

struct OperandDataLogEntry {
    LogEntry logEntry; // Log entry containing the result and timestamp
    uint64_t operandValue; // Value of the operand
    OperandType operandType; // Type of the operand (register, immediate, memory)
    Register operandRegister; // Register associated with the operand
};


struct LogStorage {
    FixedSizeQueueCacheFriendly<CacheDataLogEntry, 1024> cacheDataLogs; // Queue to store cache data log entries
    FixedSizeQueueCacheFriendly<MemoryDataLogEntry, 1024> memoryDataLogs; // Queue to store memory data log entries
    FixedSizeQueueCacheFriendly<OperandDataLogEntry, 1024> operandDataLogs; // Queue to store operand data log entries
    FixedSizeQueueCacheFriendly<LogEntry, 1024> generalLogs; // Queue to store general log entries

    LogStorage();

    void reset();
};


class EventLog
{
    private:
        static EventLog* instance;


    public:
        static EventLog& getInstance();
        
        void pushCacheDataLogEntry(const CacheDataLogEntry& entry);
        void pushMemoryDataLogEntry(const MemoryDataLogEntry& entry);
        void pushOperandDataLogEntry(const OperandDataLogEntry& entry);
        void pushGeneralDataLogEntry(const LogEntry& entry);

        void bindTicks(uint64_t* ticks); // Bind the clock ticks to the event log for timestamping

        // Reset all log queues - called when CPU is reset or at simulation boundaries
        void reset();
        
        bool isLogEmpty() const; // Check if the log is empty

        void pushCacheDataLogEntry(Result&& result, LineData* line1, LineData* line2, AddressInfo addressInfo1, AddressInfo addressInfo2);
        void pushMemoryDataLogEntry(Result&& result, LineData* lineData, uint64_t addressLine);
        void pushOperandDataLogEntry(Result&& result, uint64_t operandValue, OperandType operandType = OperandType::NONE, Register operandRegister = Register::DummyRegister);
        void pushGeneralLogEntry(Result&& result);
        
        size_t getCacheDataLogSize() const { return logs.cacheDataLogs.size(); }
        size_t getMemoryDataLogSize() const { return logs.memoryDataLogs.size(); }
        size_t getOperandDataLogSize() const { return logs.operandDataLogs.size(); }
        size_t getGeneralLogSize() const { return logs.generalLogs.size(); }


        CacheDataLogEntry getCacheDataLogEntry() { return logs.cacheDataLogs.pop(); }
        MemoryDataLogEntry getMemoryDataLogEntry() { return logs.memoryDataLogs.pop(); }
        OperandDataLogEntry getOperandDataLogEntry() { return logs.operandDataLogs.pop(); }
        LogEntry getGeneralLogEntry() { return logs.generalLogs.pop(); }
        
    private:
        EventLog() = default;
        EventLog(const EventLog&) = delete;
        EventLog& operator=(const EventLog&) = delete;

        LogStorage logs; // Store the log entries and related data

        uint64_t* clockTicks = nullptr; // Clock ticks since the start of the program

    

};


#endif //EVENT_LOG_HPP