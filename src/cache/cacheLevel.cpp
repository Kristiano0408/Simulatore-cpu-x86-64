#include "cache/cacheLevel.hpp"
#include "stats.hpp"
#include "bus.hpp"
#include "eventLog.hpp"

CacheLevel::CacheLevel(uint64_t size, uint8_t associativityValue, uint8_t latency, uint8_t fillLatency, Bus& busRef, CacheLevel* nextLevelPtr, CacheLevel* parentLevel1Ptr,
                       CacheLevel* parentLevel2Ptr, CacheLevelType cacheType, std::array<CacheLevel*, 2> L1Icourse, std::array<CacheLevel*, 2> L1Dcourse)
    : cacheSize(size), numSets((uint32_t)(size / (associativityValue * CACHE_LINE_SIZE))), bus(busRef), nextLevel(nextLevelPtr), parentLevel1(parentLevel1Ptr),
      parentLevel2(parentLevel2Ptr), L1Ipath(L1Icourse), L1Dpath(L1Dcourse), associativity(associativityValue), latencyCycles(latency), latencyFill(fillLatency), type(cacheType),
      storage(numSets, associativityValue), controller(eventHandler, numSets),
      scheduler(latencyCycles, fillLatency, &CacheController::CallBackWrapperScheduler, static_cast<void*>(&this->controller))
{
    DEBUG_LOG(debugLog("inizializzazione cache level"));
    replacementPolicy = std::make_unique<LRUReplacementPolicy>(numSets, associativityValue);
    writePolicy = std::make_unique<WriteThroughAllocate>();

    eventHandler.setContext(static_cast<void*>(this)); // Set the context pointer for the cache controller to access its own state or data when processing requests

    eventHandler.registerHandleRequestEvent(EventHandlerCacheEventType::CACHE_HIT, &CacheLevel::onHitWrapper);   // Register the onHitWrapper function to handle cache hit events
    eventHandler.registerHandleRequestEvent(EventHandlerCacheEventType::CACHE_MISS, &CacheLevel::onMissWrapper); // Register the onMissWrapper function to handle cache miss events
    eventHandler.registerHandleRequestEvent(EventHandlerCacheEventType::CACHE_HIT_CROSS_LINES,
                                            &CacheLevel::onHitCrossLinesWrapper); // Register the onHitCrossLinesWrapper function to handle cache hit cross lines events
    eventHandler.registerHandleRequestEvent(EventHandlerCacheEventType::CACHE_FILL,
                                            &CacheLevel::onFillWrapper); // Register the onFillWrapper function to handle filling a cache line with data from the next level or
                                                                         // memory based on the cache request and address
    eventHandler.registerLookupCacheEvent(&CacheLevel::lookupWrapper);   // Register the lookupWrapper function to handle cache lookup events
    eventHandler.registerHandleRequestEvent(EventHandlerCacheEventType::CACHE_WRITE_BACK, &CacheLevel::onWriteBackWrapper); // Register the onWriteBackWrapper function to handle writing back a cache line to the next level or memory based on the cache request and address information
    DEBUG_LOG(debugLog("inizializzazione cache level completata"));
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void CacheLevel::onHitWrapper(void* context, CacheEventPayload& payload)
{
    auto* cacheLevel = static_cast<CacheLevel*>(context);     // Cast the context pointer to a CacheLevel pointer
    cacheLevel->onHit(payload.addressInfo1, payload.request); // Call the onHit function to handle cache hit events
}

void CacheLevel::onMissWrapper(void* context, CacheEventPayload& payload)
{
    auto* cacheLevel = static_cast<CacheLevel*>(context); // Cast the context pointer to a CacheLevel pointer
    cacheLevel->onMiss(payload.request);                  // Call the onMiss function to handle cache miss events
}

void CacheLevel::onHitCrossLinesWrapper(void* context, CacheEventPayload& payload)
{
    auto* cacheLevel = static_cast<CacheLevel*>(context);                                     // Cast the context pointer to a CacheLevel pointer
    cacheLevel->onHitCrossLines(payload.addressInfo1, payload.addressInfo2, payload.request); // Call the onHitCrossLines function to handle cache hit cross lines events
}

void CacheLevel::onFillWrapper(void* context, CacheEventPayload& payload)
{
    auto* cacheLevel = static_cast<CacheLevel*>(context); // Cast the context pointer to a CacheLevel pointer
   
        cacheLevel->onFill(
        payload.addressInfo1, payload.request,
        *(payload.line)); // Call the onFill function to handle filling a cache line with data from the next level or memory based on the cache request and address information
}

void CacheLevel::onWriteBackWrapper(void* context, CacheEventPayload& payload)
{
    auto* cacheLevel = static_cast<CacheLevel*>(context); // Cast the context pointer to a CacheLevel pointer
    cacheLevel->onWriteBack(
        payload.addressInfo1, payload.request,
        *(payload.line)); // Call the onWriteBack function to handle writing back a cache line to the next level or memory based on the cache request and address information
}

LookUpResult CacheLevel::lookupWrapper(void* context, CacheLookupPayload& payload)
{
    DEBUG_LOG(debugLog("lookup cache"));
    auto* cacheLevel = static_cast<CacheLevel*>(context);                  // Cast the context pointer to a CacheLevel pointer
    return cacheLevel->lookupCache(payload.addressInfo, payload.dataType); // Call the lookupCache function to perform the cache lookup and return the result
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void CacheLevel::setReplacementPolicy(ReplacementPolicyType policyType)
{
    switch (policyType)
    {
        case ReplacementPolicyType::LRU:
            replacementPolicy = std::make_unique<LRUReplacementPolicy>(numSets, associativity);
            break;
        case ReplacementPolicyType::PLRU:
            replacementPolicy = std::make_unique<PLRUReplacementPolicy>(numSets, associativity);
            break;
        case ReplacementPolicyType::RANDOM:
            replacementPolicy = std::make_unique<RandomReplacementPolicy>();
            break;
        default:
            break;
    }
}

ReplacementPolicyType CacheLevel::getReplacementPolicyType() const
{
   if(auto* lrupolicy = dynamic_cast<LRUReplacementPolicy*>(replacementPolicy.get())) {
        return ReplacementPolicyType::LRU;
    } else if(auto* plrupolicy = dynamic_cast<PLRUReplacementPolicy*>(replacementPolicy.get())) {
        return ReplacementPolicyType::PLRU;
    } else if(auto* randompolicy = dynamic_cast<RandomReplacementPolicy*>(replacementPolicy.get())) {
        return ReplacementPolicyType::RANDOM;
    }
    return ReplacementPolicyType::NONE;
}


void CacheLevel::setWritePolicy(WritePolicyType policyType)
{
    switch (policyType)
    {
        case WritePolicyType::WRITE_BACK_NO_ALLOCATE:
            writePolicy = std::make_unique<WriteBackNoAllocate>();
            break;
        case WritePolicyType::WRITE_THROUGH_NO_ALLOCATE:
            writePolicy = std::make_unique<WriteThroughNoAllocate>();
            break;
        case WritePolicyType::WRITE_THROUGH_ALLOCATE:
            writePolicy = std::make_unique<WriteThroughAllocate>();
            break;
        case WritePolicyType::WRITE_BACK_ALLOCATE:
            writePolicy = std::make_unique<WriteBackAllocate>();
            break;
        default:
            break;
    }
}

WritePolicyType CacheLevel::getWritePolicyType() const
{
    if(auto* wbnaPolicy = dynamic_cast<WriteBackNoAllocate*>(writePolicy.get())) {
        return WritePolicyType::WRITE_BACK_NO_ALLOCATE;
    } else if(auto* wtnaPolicy = dynamic_cast<WriteThroughNoAllocate*>(writePolicy.get())) {
        return WritePolicyType::WRITE_THROUGH_NO_ALLOCATE;
    } else if(auto* wtaPolicy = dynamic_cast<WriteThroughAllocate*>(writePolicy.get())) {
        return WritePolicyType::WRITE_THROUGH_ALLOCATE;
    } else if(auto* wbaPolicy = dynamic_cast<WriteBackAllocate*>(writePolicy.get())) {
        return WritePolicyType::WRITE_BACK_ALLOCATE;
    }
    return WritePolicyType::NONE;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void CacheLevel::execute_operation()
{
#ifdef DEBUG
    std::string cache;

    switch (type)
    {
        case CacheLevelType::L1I:
            cache = "L1I";
            break;
        case CacheLevelType::L1D:
            cache = "L1D";
            break;
        case CacheLevelType::L2:
            cache = "L2";
            break;
        case CacheLevelType::L3:
            cache = "L3";
            break;

        default:
            break;
    }
#endif

    DEBUG_LOG(debugLog("executing operation for cache" + cache));
    scheduler.processRequests(); // Process pending cache requests based on their scheduled latency
}

void CacheLevel::scheduleRequest(CacheRequest&& request)
{
    scheduler.scheduleRequest(std::move(request)); // Schedule a new cache request for processing by the cache scheduler
}

void CacheLevel::schedulePendingRequest(PendingRequest&& pendingRequest)
{
    scheduler.schedulePendingRequest(std::move(pendingRequest)); // Schedule a pending request for processing by the cache scheduler
}

LookUpResult CacheLevel::lookupCache(const AddressInfo& addressInfo, TypeofData dataType)
{
    CacheLine* line = storage.findLine(addressInfo.setIndex, addressInfo.tag); // Find the cache line based on the set index and tag from the address information
    CacheLine* line2 = nullptr;                                                // Initialize a pointer for the second cache line in case of cross-line access
#ifdef GUI_ENABLED
    Result result{};
#endif

    if (line != nullptr) // If a matching cache line is found
    {
        if (addressInfo.offset + uint8_t(dataType) <= CACHE_LINE_SIZE) // Check if the access is within a single cache line
        {
#ifdef GUI_ENABLED

            result.success = true;                                              // Set the result to success for a hit within a single cache line
            result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
            result.errorInfo.event = EventType::CACHE_HIT;
            result.errorInfo.error = ErrorType::NONE;
            EventLog::getInstance().pushCacheDataLogEntry({std::move(result)}, nullptr, nullptr, addressInfo,
                                                          AddressInfo(0, 0, 0, 0)); // Log the cache hit event with the address and data from the cache line
#endif
            return LookUpResult::HIT; // Return HIT if it's a hit within a single cache line
        }

        AddressInfo addressInfo2 =
            controller.decodeAddress(addressInfo.address + (CACHE_LINE_SIZE - addressInfo.offset)); // Decode the address of the second cache line for cross-line access
        line2 = storage.findLine(addressInfo2.setIndex, addressInfo2.tag); // Find the second cache line for cross-line access based on the next set index and the same tag
        if (line2 != nullptr)                                              // If a matching second cache line is found for cross-line access
        {
#ifdef GUI_ENABLED
            result.success = true;                                              // Set the result to success for a hit across two cache lines
            result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
            result.errorInfo.event = EventType::CACHE_HIT;
            result.errorInfo.error = ErrorType::NONE;
            EventLog::getInstance().pushCacheDataLogEntry(std::move(result), static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), addressInfo,
                                                          addressInfo2); // Log the cache hit event with the address and data from both cache lines
#endif
            return LookUpResult::HIT_CROSS_LINES; // Return HIT_CROSS_LINES if it's a hit that spans across two cache lines
        }
#ifdef GUI_ENABLED
        result.success = false;                                             // Set the result to failure for a miss across two cache lines
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_MISS;
        result.errorInfo.error = ErrorType::LINE_NOT_FOUND;
        EventLog& log = EventLog::getInstance();
        log.pushCacheDataLogEntry({std::move(result)}, static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), addressInfo,
                                  AddressInfo(uint64_t(0), uint64_t(0), uint64_t(0), uint64_t(0))); // Log the cache miss event with the address and data from the first cache line
#endif
        return LookUpResult::MISS; // Return MISS if the second cache line for cross-line access is not found, indicating a miss across two cache lines
    }
#ifdef GUI_ENABLED
    result.success = false;                                             // Set the result to failure for a miss within a single cache line
    result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
    result.errorInfo.event = EventType::CACHE_MISS;
    result.errorInfo.error = ErrorType::LINE_NOT_FOUND;

    EventLog::getInstance().pushCacheDataLogEntry(
        std::move(result), static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), addressInfo,
        AddressInfo(uint64_t(0), uint64_t(0), uint64_t(0), uint64_t(0))); // Log the cache miss event with the address and data from the first cache line
#endif
    return LookUpResult::MISS; // Return MISS if no matching cache line is found
}

void CacheLevel::onHit(const AddressInfo& addressInfo, CacheRequest& request)
{
    if (type != CacheLevelType::L1I && type != CacheLevelType::L1D)
    {
        
        if (request.type == RequestType::WRITE_THROUGH || request.type == RequestType::WRITE_BACK || request.type == RequestType::WRITE || request.type == RequestType::WRITE_AFTER_ALLOCATE_MISS)
        {
            writeSingleLine(addressInfo, request);
             if (int8_t lineIndex = storage.findLineIndex(addressInfo.setIndex, addressInfo.tag);
                lineIndex >= 0) // If a matching cache line is found based on the set index and tag from the address information
            {
                replacementPolicy->updateOnAccess(storage.getSet(addressInfo.setIndex),
                                                  uint8_t(lineIndex)); // Update the replacement policy on cache access to reflect the most recently used line
            }
            return;
        }
        

        int8_t lineIndex = storage.findLineIndex(addressInfo.setIndex, addressInfo.tag);
        if (lineIndex < 0)
        {
            // error Hendling
        }
        replacementPolicy->updateOnAccess(storage.getSet(addressInfo.setIndex), (uint8_t)lineIndex);
        CacheLine* line = storage.findLine(addressInfo.setIndex, addressInfo.tag);

        if(request.type == RequestType::READ_FOR_ALLOCATE)
        {
           
            fillUpUntilFirstMissForAllocate(request, line, addressInfo); // Call the fillUpUntilFirstMissForAllocate function to fill cache lines in all parent levels until the first miss is encountered for write allocate requests
            CacheLevel* targetLevel = getTargetLevelForWriteAllocate(request.writeAllocateTarget); // Get the target cache level for write allocate requests based on the request's writeAllocateTarget

            PendingRequest originalPendingRequest = PendingRequest();
            originalPendingRequest.request = request;
            originalPendingRequest.request.type = RequestType::WRITE_AFTER_ALLOCATE_MISS; // Update the request type to indicate that it is a write after allocate miss
            targetLevel->schedulePendingRequest(std::move(originalPendingRequest)); // Schedule the fill request for the first cache line to be processed by the target cache level
            return;
        }

        request.typeofL1 == CacheLevelType::L1I ? fillToL1I(line, addressInfo) : fillToL1D(line, addressInfo);

        // recreating the original request for L1
        PendingRequest originalPendingRequest = PendingRequest();
        originalPendingRequest.request = request;

        originalPendingRequest.request.type = originalPendingRequest.request.type == RequestType::READ ? RequestType::READ_AFTER_FILL : RequestType::WRITE_AFTER_FILL;
        switch (request.typeofL1)
        {
            case CacheLevelType::L1I:
                L1Ipath[1]->schedulePendingRequest(std::move(originalPendingRequest));
                break;
            case CacheLevelType::L1D:
                L1Dpath[1]->schedulePendingRequest(std::move(originalPendingRequest));
                break;
            default:
                // error handling
                break;
        }

        return;
    }

    
    switch (request.type)
    {
        case RequestType::READ:
        case RequestType::READ_AFTER_FILL:
            readSingleLine(addressInfo, request); // Call the read function to handle cache read operations based on
            DEBUG_LOG(debugLog("read single line"));
            if (int8_t lineIndex = storage.findLineIndex(addressInfo.setIndex, addressInfo.tag);
                lineIndex >= 0) // If a matching cache line is found based on the set index and tag from the address information
            {
                replacementPolicy->updateOnAccess(storage.getSet(addressInfo.setIndex),
                                                  uint8_t(lineIndex)); // Update the replacement policy on cache access to reflect the most recently used line
            }
            break;

        case RequestType::WRITE:
        case RequestType::WRITE_AFTER_FILL:
        case RequestType::WRITE_AFTER_ALLOCATE_MISS:
            writeSingleLine(addressInfo, request); // Call the write function to handle cache write operations based on the address information and cache request
            if (int8_t lineIndex = storage.findLineIndex(addressInfo.setIndex, addressInfo.tag);
                lineIndex >= 0) // If a matching cache line is found based on the set index and tag from the address information
            {
                replacementPolicy->updateOnAccess(storage.getSet(addressInfo.setIndex),
                                                  uint8_t(lineIndex)); // Update the replacement policy on cache access to reflect the most recently used line
            }
            break;

        default:
            break;
    }
}

void CacheLevel::onHitCrossLines(const AddressInfo& addressInfo1, const AddressInfo& addressInfo2, CacheRequest& request)
{
    if (type != CacheLevelType::L1I && type != CacheLevelType::L1D)
    {
        if (request.type == RequestType::WRITE || request.type == RequestType::WRITE_BACK || request.type == RequestType::WRITE_THROUGH || request.type == RequestType::WRITE_DOUBLE_AFTER_ALLOCATE_MISS)
        {
            writeCrossLines(
                addressInfo1, addressInfo2,
                request); // Call the writeCrossLines function to handle cache write operations that span across two cache lines based on the address information and cache request
            if (int8_t lineIndex = storage.findLineIndex(addressInfo1.setIndex, addressInfo1.tag);
                lineIndex >= 0) // If a matching cache line is found based on the set index and tag from the address information
            {
                replacementPolicy->updateOnAccess(storage.getSet(addressInfo1.setIndex),
                                                  uint8_t(lineIndex)); // Update the replacement policy on cache access to reflect the most recently used line
            }
            if (int8_t lineIndex = storage.findLineIndex(addressInfo2.setIndex, addressInfo2.tag);
                lineIndex >= 0) // If a matching cache line is found based on the set index and tag from the address information
            {
                replacementPolicy->updateOnAccess(storage.getSet(addressInfo2.setIndex),
                                                  uint8_t(lineIndex)); // Update the replacement policy on cache access to reflect the most recently used line
            }
            return;
        }
       

        int8_t lineIndex1 = storage.findLineIndex(addressInfo1.setIndex, addressInfo1.tag);
        if (lineIndex1 < 0)
        {
            // error Hendling
        }
        replacementPolicy->updateOnAccess(storage.getSet(addressInfo1.setIndex), (uint8_t)lineIndex1);
        CacheLine* line1 = storage.findLine(addressInfo1.setIndex, addressInfo1.tag);

        int8_t lineIndex2 = storage.findLineIndex(addressInfo2.setIndex, addressInfo2.tag);
        if (lineIndex2 < 0)
        {
            // error Hendling
        }
        replacementPolicy->updateOnAccess(storage.getSet(addressInfo2.setIndex), (uint8_t)lineIndex2);
        CacheLine* line2 = storage.findLine(addressInfo2.setIndex, addressInfo2.tag);

        if(request.type == RequestType::READ_FOR_ALLOCATE)
        {    
            fillUpUntilFirstMissForAllocateDouble(request, line1, line2, addressInfo1, addressInfo2); // Call the fillUpUntilFirstMissForAllocateDouble function to fill cache lines in all parent levels until the first miss is encountered for write allocate requests that span across two cache lines

            CacheLevel* targetLevel = getTargetLevelForWriteAllocate(request.writeAllocateTarget); // Get the target cache level for write allocate requests based on the request's writeAllocateTarget

            PendingRequest originalPendingRequest = PendingRequest();
            originalPendingRequest.request = request;
            originalPendingRequest.request.type = RequestType::WRITE_DOUBLE_AFTER_ALLOCATE_MISS; // Update the request type to indicate that it is a write after allocate miss
            targetLevel->schedulePendingRequest(std::move(originalPendingRequest)); // Schedule the fill request for the first cache line to be processed by the target cache level
            return;
        }


        request.typeofL1 == CacheLevelType::L1I ? fillToL1Idouble(line1, line2, addressInfo1, addressInfo2) : fillToL1Ddouble(line1, line2, addressInfo1, addressInfo2);

        // recreating the original request for L1
        PendingRequest originalPendingRequest = PendingRequest();
        originalPendingRequest.request = request;

        originalPendingRequest.request.type = originalPendingRequest.request.type == RequestType::READ ? RequestType::READ_DOUBLE_AFTER_FILL : RequestType::WRITE_DOUBLE_AFTER_FILL;
        switch (request.typeofL1)
        {
            case CacheLevelType::L1I:
                L1Ipath[1]->schedulePendingRequest(std::move(originalPendingRequest));
                break;
            case CacheLevelType::L1D:
                L1Dpath[1]->schedulePendingRequest(std::move(originalPendingRequest));
                break;
            default:
                // error handling
                break;
        }

        return;
    }

    // Handle cache hit events that span across two cache lines based on the address information and cache request
    // This function will involve reading or writing data that spans across two cache lines and updating the replacement policy accordingly
    switch (request.type)
    {
        case RequestType::READ:
        case RequestType::READ_DOUBLE_AFTER_FILL:
            readCrossLines(
                addressInfo1, addressInfo2,
                request); // Call the readCrossLines function to handle cache read operations that span across two cache lines based on the address information and cache request
            if (int8_t lineIndex = storage.findLineIndex(addressInfo1.setIndex, addressInfo1.tag);
                lineIndex >= 0) // If a matching cache line is found based on the set index and tag from the address information
            {
                replacementPolicy->updateOnAccess(storage.getSet(addressInfo1.setIndex),
                                                  uint8_t(lineIndex)); // Update the replacement policy on cache access to reflect the most recently used line
            }
            if (int8_t lineIndex = storage.findLineIndex(addressInfo2.setIndex, addressInfo2.tag);
                lineIndex >= 0) // If a matching cache line is found based on the set index and tag from the address information
            {
                replacementPolicy->updateOnAccess(storage.getSet(addressInfo2.setIndex),
                                                  uint8_t(lineIndex)); // Update the replacement policy on cache access to reflect the most recently used line
            }
            break;

        case RequestType::WRITE:
        case RequestType::WRITE_DOUBLE_AFTER_FILL:
        case RequestType::WRITE_DOUBLE_AFTER_ALLOCATE_MISS:
            writeCrossLines(
                addressInfo1, addressInfo2,
                request); // Call the writeCrossLines function to handle cache write operations that span across two cache lines based on the address information and cache request
            if (int8_t lineIndex = storage.findLineIndex(addressInfo1.setIndex, addressInfo1.tag);
                lineIndex >= 0) // If a matching cache line is found based on the set index and tag from the address information
            {
                replacementPolicy->updateOnAccess(storage.getSet(addressInfo1.setIndex),
                                                  uint8_t(lineIndex)); // Update the replacement policy on cache access to reflect the most recently used line
            }
            if (int8_t lineIndex = storage.findLineIndex(addressInfo2.setIndex, addressInfo2.tag);
                lineIndex >= 0) // If a matching cache line is found based on the set index and tag from the address information
            {
                replacementPolicy->updateOnAccess(storage.getSet(addressInfo2.setIndex),
                                                  uint8_t(lineIndex)); // Update the replacement policy on cache access to reflect the most recently used line
            }
            break;

        default:
            break;
    }
}

void CacheLevel::onMiss(CacheRequest& request)
{

    DEBUG_LOG(debugLog("gestione miss"));
    if (type != CacheLevelType::L3) // If there is a next cache level (L2 or L3)
    {
        if(request.type == RequestType::WRITE)
        {
            request.type = writePolicy->writeAllocateOnMiss() ? RequestType::READ_FOR_ALLOCATE : RequestType::WRITE;
            request.writeAllocateTarget = (writePolicy->writeAllocateOnMiss() && request.writeAllocateTarget == CacheLevelType::NONE) ? type : request.writeAllocateTarget; // Set the target cache level for write allocate requests if the write policy allows it
        }
        DEBUG_LOG(debugLog("invio a livello successivo"));
        nextLevel->scheduleRequest(std::move(request)); // Schedule the request to be processed by the next cache level
    }
    else
    {
        DEBUG_LOG(debugLog("invio ram"));
        if (request.type == RequestType::WRITE || request.type == RequestType::READ_FOR_ALLOCATE)
        {
            request.type = writePolicy->writeAllocateOnMiss() ? RequestType::READ_MEMORY_FOR_WRITE_MISS : RequestType::WRITE_NO_ALLOCATE_MEMORY; // Update the request type to READ_MEMORY_FOR_WRITE_MISS if the write policy allows write allocate on miss, otherwise set it to WRITE_NO_ALLOCATE_MEMORY
            request.writeAllocateTarget = (writePolicy->writeAllocateOnMiss() && request.writeAllocateTarget == CacheLevelType::NONE) ? type : request.writeAllocateTarget; // Set the target cache level for write allocate requests if the write policy allows it

        }
        bus.getCPU().getCacheManager().getMemoryScheduler().scheduleMemoryRequest(
            std::move(request)); // Schedule the request to be processed by the memory scheduler if there is no next cache level
    }
}

void CacheLevel::propagateWriteToNextLevel(CacheRequest& request, bool propagateCallback)
{
    auto writeRequest = CacheRequest();       // Create a new cache request based on the original request to propagate the write operation to the next cache level or memory
    writeRequest.type = RequestType::WRITE_THROUGH;   // Set the request type to WRITE for the new cache request
    writeRequest.address = request.address;   // Set the address for the new cache request to
    writeRequest.dataType = request.dataType; // Set the data type for the new cache request to match the original request
    writeRequest.data = request.data;         // Set the data for the new cache request to match the original request
    writeRequest.callback =
        propagateCallback ? request.callback : nullptr; // Set the callback for the new cache request based on the write policy's write allocate behavior(if miss we have to
                                                        // propagate the callback to the next level, otherwise we don't need to propagate the callback)

    if (nextLevel != nullptr) // If there is a next cache level (L2 or L3)
    {
        nextLevel->scheduleRequest(std::move(writeRequest)); // Schedule the write request to be processed by the next cache level
    }
    else
    {
        writeRequest.type = RequestType::WRITE; // Set the request type to WRITE_MEMORY for the new cache request if there is no next cache level
        bus.getCPU().getCacheManager().getMemoryScheduler().scheduleMemoryRequest(
            std::move(writeRequest)); // Schedule the write request to be processed by the memory scheduler if there is no next cache level
    }
}

void CacheLevel::readSingleLine(const AddressInfo& addressInfo, CacheRequest& request)
{
    MaxCPUInstructionLength response{};
    bool success = false;                                                      // Initialize a variable to track the success status of the request
    CacheLine* line = storage.findLine(addressInfo.setIndex, addressInfo.tag); // Find the cache line based on the set index and tag from the address informatio
#ifdef GUI_ENABLED
    Result result{};
#endif
    if (line != nullptr) // If a matching cache line is found
    {

        std::memcpy(response.data(), line->data.data() + addressInfo.offset,
                    size_t(request.dataType)); // Copy the requested data from the cache line to the request's data buffer based on the offset and data type
        success = true;
#ifdef GUI_ENABLED             // Indicate that the request was successful if a matching cache line is found and the data is extracted successfully
        result.success = true; // Set the result to success for a hit within a single cache line
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_READ;
        result.errorInfo.error = ErrorType::NONE;

        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), &(line->data), static_cast<LineData*>(nullptr), addressInfo,
                                                      AddressInfo(0, 0, 0, 0)); // Log the cache hit event with the address and data from the cache line
#endif
    }
    else
    {
#ifdef GUI_ENABLED
        result.success = false;                                             // Set the result to failure for a miss within a single cache line
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_READ;
        result.errorInfo.error = ErrorType::OUT_OF_BOUNDS;
        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), AddressInfo(0, 0, 0, 0),
                                                      AddressInfo(0, 0, 0, 0));
#endif
    }

    if(success)
    {
        bus.getCPU().cacheResponseQueue[request.requestID] = std::move(response); // Add the completed request to the CPU's cache response queue for further processing by the CPU
    }

    if (success && (request.callback != nullptr)) // If the request was successful and there is a callback function defined for the request
    {
        request.callback(request.callbackContext);
    }
}

void CacheLevel::readCrossLines(const AddressInfo& addressInfo1, const AddressInfo& addressInfo2, CacheRequest& request)
{
    MaxCPUInstructionLength response{};
    CacheLine* line1 = storage.findLine(addressInfo1.setIndex, addressInfo1.tag); // Find the first cache line based on the set index and tag from the address information
    CacheLine* line2 = storage.findLine(addressInfo2.setIndex, addressInfo2.tag); // Find the second cache line based on the set index and tag from the address information
    bool success = false;
#ifdef GUI_ENABLED
    Result result{};
#endif

    if (line1 != nullptr && line2 != nullptr) // If both cache lines are found for the cross-line access
    {
        std::memcpy(response.data(), line1->data.data() + addressInfo1.offset,
                    (CACHE_LINE_SIZE - addressInfo1.offset)); // Copy the requested data from the first cache line to the data buffer based on the offset and data type
        std::memcpy(response.data() + (CACHE_LINE_SIZE - addressInfo1.offset), line2->data.data(),
                    size_t(request.dataType) -
                        (CACHE_LINE_SIZE - addressInfo1.offset)); // Copy the remaining data from the second cache line to the data buffer based on the offset and data type
        success = true;
#ifdef GUI_ENABLED
        // Indicate that the request was successful if both cache lines are found and the data is extracted successfully
        result.success = true;                                              // Set the result to success for a hit across two cache lines
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_READ;
        result.errorInfo.error = ErrorType::NONE;
        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), &(line1->data), &(line2->data), addressInfo1, addressInfo2);
#endif
    }
    else
    {
#ifdef GUI_ENABLED
        result.success = false;                                             // Set the result to failure for a miss across two cache lines
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_READ;
        result.errorInfo.error = ErrorType::OUT_OF_BOUNDS;

        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), AddressInfo(0, 0, 0, 0),
                                                      AddressInfo(0, 0, 0, 0));
#endif
    }

    if (success) {
        bus.getCPU().cacheResponseQueue[request.requestID] = std::move(response); // Add the completed request to the CPU's cache response queue for further processing by the CPU
    }

    if (success && (request.callback != nullptr)) // If the request was successful and there is a callback function defined for the request
    {
        request.callback(request.callbackContext);
    }
}

void CacheLevel::writeSingleLine(const AddressInfo& addressInfo, CacheRequest& request)
{
    CacheLine* line = storage.findLine(addressInfo.setIndex, addressInfo.tag); // Find the cache line based on the set index and tag from the address information
    MaxCPUInstructionLength response{};
    bool success = false; // Initialize a variable to track the success status of the request
#ifdef GUI_ENABLED
    Result result{};
#endif

    if (line != nullptr) // If a matching cache line is found
    {
        std::memcpy(line->data.data() + addressInfo.offset, request.data.data(),
                    size_t(request.dataType)); // Copy the data from the request's data buffer to the cache line based on the offset and data type
        success = true;
#ifdef GUI_ENABLED             // Indicate that the request was successful if a matching cache line is found and the data is written successfully
        result.success = true; // Set the result to success for a hit within a single cache line
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_WRITE;
        result.errorInfo.error = ErrorType::NONE;

        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), &(line->data), static_cast<LineData*>(nullptr), addressInfo,
                                                      AddressInfo(0, 0, 0, 0)); // Log the cache hit event with the address and data from the cache line
#endif

        if (writePolicy->writeThroughOnHit()) // If the write policy is set to write-through
        {
            line->dirty = false;                       // Mark the cache line as not dirty since the write is propagated to the next level or memory
            propagateWriteToNextLevel(request, false); // Propagate the write to the next cache level or memory if the write policy is write-through
        }
        else // If the write policy is set to write-back
        {
            
            line->dirty = true; // Mark the cache line as dirty since it has been modified
        }
    }
    else
    {
        success = false;
#ifdef GUI_ENABLED                                                          // Indicate that the request was not successful if no matching cache line is found
        result.success = false;                                             // Set the result to failure for a miss within a single cache line
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_WRITE;
        result.errorInfo.error = ErrorType::OUT_OF_BOUNDS;

        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), AddressInfo(0, 0, 0, 0),
                                                      AddressInfo(0, 0, 0, 0));
#endif
    }

    if (success) {
        bus.getCPU().cacheResponseQueue[request.requestID] = std::move(response); // Add the completed request to the CPU's cache response queue for further processing by the CPU
    }
    if (success && (request.callback != nullptr)) // If the request was successful and there is a callback function defined for the request
    {
        request.callback(request.callbackContext);
    }
}

void CacheLevel::writeCrossLines(const AddressInfo& addressInfo1, const AddressInfo& addressInfo2, CacheRequest& request)
{
    CacheLine* line1 = storage.findLine(addressInfo1.setIndex, addressInfo1.tag); // Find the first cache line based on the set index and tag from the address information
    CacheLine* line2 = storage.findLine(addressInfo2.setIndex, addressInfo2.tag); // Find the second cache line based on the set index and tag from the address information
    MaxCPUInstructionLength response{};
    bool success = false; // Initialize a variable to track the success status of the request
#ifdef GUI_ENABLED
    Result result{};
#endif

    if (line1 != nullptr && line2 != nullptr) // If both cache lines are found for the cross-line access
    {
        std::memcpy(line1->data.data() + addressInfo1.offset, request.data.data(),
                    (CACHE_LINE_SIZE - addressInfo1.offset)); // Copy the data from the request's data buffer to the first cache line based on the offset and data type
        std::memcpy(
            line2->data.data(), request.data.data() + (CACHE_LINE_SIZE - addressInfo1.offset),
            size_t(request.dataType) -
                (CACHE_LINE_SIZE - addressInfo1.offset)); // Copy the remaining data from the request's data buffer to the second cache line based on the offset and data type

        success = true; // Indicate that the request was successful if both cache lines are found and the data is written successfully
#ifdef GUI_ENABLED
        result.success = true;                                              // Set the result to success for a hit across two cache lines
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_WRITE;
        result.errorInfo.error = ErrorType::NONE;
        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), &(line1->data), &(line2->data), addressInfo1, addressInfo2);
#endif

        if (writePolicy->writeThroughOnHit()) // If the write policy is set to write-through
        {
            line1->dirty = false;                      // Mark the first cache line as not dirty since the write is propagated to the next level or memory
            line2->dirty = false;                      // Mark the second cache line as not dirty since the write is propagated to the next level or memory
            propagateWriteToNextLevel(request, false); // Propagate the write to the next cache level or memory for both cache lines if the write policy is write-through
        }
        else // If the write policy is set to write-back
        {
            line1->dirty = true; // Mark the first cache line as dirty since it has been modified
            line2->dirty = true; // Mark the second cache line as dirty since it has been modified
        }
    }
    else
    {
#ifdef GUI_ENABLED
        result.success = false;                                             // Set the result to failure for a miss across two cache lines
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_WRITE;
        result.errorInfo.error = ErrorType::OUT_OF_BOUNDS;

        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), AddressInfo(0, 0, 0, 0),
                                                      AddressInfo(0, 0, 0, 0));
#endif
    }
    if (success) {
        bus.getCPU().cacheResponseQueue[request.requestID] = std::move(response); // Add the completed request to the CPU's cache response queue for further processing by the CPU
    }
    if (success && (request.callback != nullptr)) // If the request was successful and there is a callback function defined for the request
    {
        request.callback(request.callbackContext);
    }
}

void CacheLevel::onFill(const AddressInfo& addressInfo, [[maybe_unused]] CacheRequest& request, CacheLine& line)
{
#ifdef GUI_ENABLED
    Result resultFill{};
#endif

    DEBUG_LOG(debugLog("riempimento fill"));
    AddressInfo adressInfoCurrentLevel = controller.decodeAddress(addressInfo.address);
    CacheSet& set = storage.getSet(adressInfoCurrentLevel.setIndex);
    int8_t existingLineIndex = storage.findLineIndex(adressInfoCurrentLevel.setIndex, adressInfoCurrentLevel.tag);
    if (existingLineIndex != -1) // If a matching cache line is found for the fill
    {
        CacheLine lineToLoad = line;
        lineToLoad.tag = adressInfoCurrentLevel.tag; // Set the tag for the cache line to load based on the tag from the address information
        lineToLoad.valid = true;                      // Mark the cache line to load as valid since
      
        storage.loadLine(adressInfoCurrentLevel.setIndex, lineToLoad,static_cast<uint8_t>(existingLineIndex)); // Load the data into the cache line at the specified set index and tag using the storage's load function, which will handle the actual filling of
                                 // the cache line with data from the lower level or memory based on the cache line provided in the request

        DEBUG_LOG(debugLog("RIGA CARICATA"));
        replacementPolicy->onLineLoaded(set, static_cast<uint8_t>(existingLineIndex));
    }
    DEBUG_LOG(debugLog("set ottenuto"));
    uint8_t lineIndex = replacementPolicy->selectLineToReplace(storage.getSet(adressInfoCurrentLevel.setIndex)); // Select the cache line to replace based on the replacement policy for the specified set index
    DEBUG_LOG(debugLog("linea trovata"));
    CacheLine& victim = set.lines[lineIndex];
    uint64_t victimAddress = CacheMaskAndUtilities::composeAddress(numSets,adressInfoCurrentLevel.setIndex, 0, victim.tag);
    std::array<CacheLevel*, 2>& pathToInvalidate = (request.typeofL1 == CacheLevelType::L1D) ? L1Dpath : L1Ipath;
        for (CacheLevel* parentLevel : pathToInvalidate)
        {
            if (parentLevel == nullptr)
                continue;
            AddressInfo parentAddressInfo = parentLevel->controller.decodeAddress(victimAddress);
            CacheLine* parentLine = parentLevel->storage.findLine(parentAddressInfo.setIndex, parentAddressInfo.tag);
            if (parentLine != nullptr)
            {
                if(parentLine->dirty)
                {
                    parentLevel->onWriteBack(parentAddressInfo, request, *parentLine); // If the corresponding cache line in the parent level is dirty, perform a write-back operation to propagate the modified data to the next level or memory
                }
                parentLine->valid = false; // Invalidate the corresponding cache line in the parent level if it exists to maintain cache coherence and ensure that the data is not used after being evicted from the current level
            }
        }
    if (victim.valid && victim.dirty)
    {
#ifdef GUI_ENABLED
        Result resultEviction{};
        resultEviction.success = true;
        resultEviction.errorInfo.source = getComponentTypeFromCacheLevelType(type);
        resultEviction.errorInfo.event = EventType::CACHE_EVICT;
        resultEviction.errorInfo.error = ErrorType::NONE;

        EventLog::getInstance().pushCacheDataLogEntry(std::move(resultEviction), static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), addressInfo,
                                                      AddressInfo(0, 0, 0, 0));
#endif
        onEviction(controller.decodeAddress(victimAddress), victim);
       
       
        
    }

    // no need to check dirty, because this mecanic is done when we create the fill request in others levels
    DEBUG_LOG(debugLog("CARICAMENTO LINEA"));


    CacheLine lineToLoad = line;
    lineToLoad.tag = adressInfoCurrentLevel.tag; // Set the tag for the cache line to load based on the tag from the address information
    lineToLoad.valid = true;                      // Mark the cache line to load as valid since
    storage.loadLine(adressInfoCurrentLevel.setIndex, lineToLoad,
                     lineIndex); // Load the data into the cache line at the specified set index and tag using the storage's load function, which will handle the actual filling of
                                 // the cache line with data from the lower level or memory based on the cache line provided in the request

    DEBUG_LOG(debugLog("RIGA CARICATA"));
    replacementPolicy->onLineLoaded(set, lineIndex);
#ifdef GUI_ENABLED
    resultFill.success = true;
    resultFill.errorInfo.source = getComponentTypeFromCacheLevelType(type);
    resultFill.errorInfo.event = EventType::CACHE_FILL;
    resultFill.errorInfo.error = ErrorType::NONE;

    EventLog::getInstance().pushCacheDataLogEntry(std::move(resultFill), static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), AddressInfo(0, 0, 0, 0),
                                                  AddressInfo(0, 0, 0, 0));
#endif

    // The actual filling of the cache line with data from the lower level or memory will be handled in the onHit or onMiss functions based on whether the line was found or not,
    // and the replacement policy will be updated accordingly to reflect the most recently used line
}

void CacheLevel::onWriteBack(const AddressInfo& addressInfo, [[maybe_unused]] CacheRequest& request,  CacheLine& line)
{
    DEBUG_LOG(debugLog("scrittura back"));

#ifdef GUI_ENABLED
    Result result{};
#endif
    uint64_t address = addressInfo.address - addressInfo.offset; // Calculate the starting address of the cache line based on the address information and offset
    AddressInfo addressInfoCurrentLevel = controller.decodeAddress(address); // Decode the starting address of the cache line to get the set index and tag for the current cache level
    CacheLine* lineToWriteBack = storage.findLine(addressInfoCurrentLevel.setIndex, addressInfoCurrentLevel.tag); // Find the cache line to write back based on the set index and tag from the address information
    if (lineToWriteBack != nullptr) // If a matching cache line is found for the write-back operation
    {
        std::memcpy(lineToWriteBack->data.data(), line.data.data(),
                    size_t(request.dataType)); // Copy the data from the request's data buffer to the cache line based on the offset and data type
        lineToWriteBack->valid = true; // Mark the cache line as valid
        lineToWriteBack->dirty = true;
                    #ifdef GUI_ENABLED             // Indicate that the request was successful if a matching cache line is found and the data is written successfully
        result.success = true; // Set the result to success for a hit within a single cache line
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_WRITE;
        result.errorInfo.error = ErrorType::NONE;

        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), &(lineToWriteBack->data), static_cast<LineData*>(nullptr), addressInfo,
                                                      AddressInfo(0, 0, 0, 0)); // Log the cache hit event with the address and data from the cache line
#endif

      
    }
    else
    {
        onEviction(addressInfoCurrentLevel, line); // If no matching cache line is found for the write-back operation, call the onEviction function to handle the eviction of the cache line and propagate the write-back to the next level or memory
#ifdef GUI_ENABLED                                                         
        result.success = false;                                             // Set the result to failure for a miss within a single cache line
        result.errorInfo.source = getComponentTypeFromCacheLevelType(type); // Set the source of the error information based on the cache level type
        result.errorInfo.event = EventType::CACHE_WRITE;
        result.errorInfo.error = ErrorType::OUT_OF_BOUNDS;

        EventLog::getInstance().pushCacheDataLogEntry(std::move(result), static_cast<LineData*>(nullptr), static_cast<LineData*>(nullptr), AddressInfo(0, 0, 0, 0),
                                                      AddressInfo(0, 0, 0, 0));
#endif
    }


}


void CacheLevel::onEviction(const AddressInfo& addressInfo, const CacheLine& line)
{
    CacheRequest writeBack;
    writeBack.type = RequestType::WRITE_BACK;
    writeBack.address = addressInfo.address; // indirizzo ricostruito della linea vittima
    writeBack.dataType = TypeofData::ARRAY_64B;
    writeBack.requestID = 0;
    writeBack.callback = nullptr; // fire-and-forget, nessuno aspetta

    CacheLine victim = line;

    PendingRequest pendingRequest = PendingRequest();
    pendingRequest.request = std::move(writeBack);
    pendingRequest.line = std::move(victim);

    if (nextLevel != nullptr)
    {
        nextLevel->schedulePendingRequest(std::move(pendingRequest));
    }
    else{
        pendingRequest.request.type = RequestType::WRITE_BACK;
        bus.getCPU().getCacheManager().getMemoryScheduler().schedulePendingRequest(std::move(pendingRequest));
    }
       
}


void CacheLevel::fillUpUntilFirstMissForAllocate(CacheRequest& request, CacheLine* line,const AddressInfo& addressInfo)
{
    CacheLevelType targetLevel = request.writeAllocateTarget; // Get the target cache level for write allocate requests based on the request's writeAllocateTarget field
    if(targetLevel == CacheLevelType::NONE) // If the target cache level is NONE, it means that the write allocate request should be handled by the current cache level
    {
        return; // Return without filling any parent levels since the current cache level will handle the write allocate request
    }

    std::array<CacheLevel*, 2>& parentLevels = (request.typeofL1 == CacheLevelType::L1I) ? L1Ipath : L1Dpath; // Get the path to the parent cache levels based on the request's typeofL1 field

     auto MakeFillPendingRequest = [&]()
    {
        CacheRequest fillRequest = CacheRequest();
        fillRequest.address = addressInfo.address - addressInfo.offset; // adress start line
        fillRequest.dataType = TypeofData::ARRAY_64B;
        fillRequest.type = RequestType::FILL;
        fillRequest.typeofL1 = CacheLevelType::NONE;
        PendingRequest fillPendingRequest = PendingRequest();
        fillPendingRequest.line = *line;
        fillPendingRequest.request = fillRequest;

        return fillPendingRequest;
    };

    for (CacheLevel* parentLevel : parentLevels)
    {
        if(parentLevel != nullptr)
        {
            CacheLevelType parentLevelType = parentLevel->type; // Get the type of the parent cache level to determine if it matches the target cache level for write allocate requests
            if(static_cast<uint8_t>(parentLevelType) > static_cast<uint8_t>(targetLevel) && (parentLevelType != CacheLevelType::L1I && parentLevelType != CacheLevelType::L1D)) // If the parent cache level type is greater than the target cache level and is not NONE, it means that we have reached the target cache level for write allocate requests
            {
                parentLevel->schedulePendingRequest(MakeFillPendingRequest()); // Schedule the fill request to be processed by the parent cache level
              
            }
            else if(static_cast<uint8_t>(parentLevelType) == static_cast<uint8_t>(targetLevel)) // If the parent cache level type matches the target cache level for write allocate requests, we have reached the target cache level
            {
                parentLevel->schedulePendingRequest(MakeFillPendingRequest()); // Schedule the fill request to be processed by the parent cache level
            }
            else
            {
                break; // If the parent cache level type is less than the target cache level, we have reached a cache level that is not relevant for write allocate requests, so we break out of the loop
            }
        }
    }
}

void CacheLevel::fillUpUntilFirstMissForAllocateDouble(CacheRequest& request, CacheLine* line1, CacheLine* line2, const AddressInfo& addressInfo1, const AddressInfo& addressInfo2)
{
    CacheLevelType targetLevel = request.writeAllocateTarget; // Get the target cache level for write allocate requests based on the request's writeAllocateTarget field
    if(targetLevel == CacheLevelType::NONE) // If the target cache level is NONE, it means that the write allocate request should be handled by the current cache level
    {
        return; // Return without filling any parent levels since the current cache level will handle the write allocate request
    }

    std::array<CacheLevel*, 2>& parentLevels = (request.typeofL1 == CacheLevelType::L1I) ? L1Ipath : L1Dpath; // Get the path to the parent cache levels based on the request's typeofL1 field

     auto MakeFillPendingRequest1 = [&]()
    {
        CacheRequest fillRequest = CacheRequest();
        fillRequest.address = addressInfo1.address - addressInfo1.offset; // adress start line
        fillRequest.dataType = TypeofData::ARRAY_64B;
        fillRequest.type = RequestType::FILL;
        fillRequest.typeofL1 = CacheLevelType::NONE;
        PendingRequest fillPendingRequest = PendingRequest();
        fillPendingRequest.line = *line1;
        fillPendingRequest.request = fillRequest;

        return fillPendingRequest;
    };

    auto MakeFillPendingRequest2 = [&]()
    {
        CacheRequest fillRequest = CacheRequest();
        fillRequest.address = addressInfo2.address - addressInfo2.offset; // adress start line
        fillRequest.dataType = TypeofData::ARRAY_64B;
        fillRequest.type = RequestType::FILL;
        fillRequest.typeofL1 = CacheLevelType::NONE;
        PendingRequest fillPendingRequest = PendingRequest();
        fillPendingRequest.line = *line2;
        fillPendingRequest.request = fillRequest;

        return fillPendingRequest;
    };

    for (CacheLevel* parentLevel : parentLevels)
    {
        if(parentLevel != nullptr)
        {
            CacheLevelType parentLevelType = parentLevel->type; // Get the type of the parent cache level to determine if it matches the target cache level for write allocate requests
            if(static_cast<uint8_t>(parentLevelType) > static_cast<uint8_t>(targetLevel) && (parentLevelType != CacheLevelType::L1I && parentLevelType != CacheLevelType::L1D)) // If the parent cache level type is greater than the target cache level and is not NONE, it means that we have reached the target cache level for write allocate requests
            {
                parentLevel->schedulePendingRequest(MakeFillPendingRequest1()); // Schedule the fill request to be processed by the parent cache level
                parentLevel->schedulePendingRequest(MakeFillPendingRequest2()); // Schedule the fill request to be processed by the parent cache level
              
            }
            else if(static_cast<uint8_t>(parentLevelType) == static_cast<uint8_t>(targetLevel)) // If the parent cache level type matches the target cache level for write allocate requests, we have reached the target cache level
            {
                parentLevel->schedulePendingRequest(MakeFillPendingRequest1()); // Schedule the fill request to be processed by the parent cache level
                parentLevel->schedulePendingRequest(MakeFillPendingRequest2()); // Schedule the fill request to be processed by the parent cache level
            }
            else
            {
                break; // If the parent cache level type is less than the target cache level, we have reached a cache level that is not relevant for write allocate requests, so we break out of the loop
            }
        }
    }
}

CacheLevel* CacheLevel::getTargetLevelForWriteAllocate(CacheLevelType writeAllocateTarget)
{
    if (writeAllocateTarget == CacheLevelType::NONE)
    {
        return nullptr; // If the target cache level is NONE, return nullptr to indicate that there is no target cache level for write allocate requests
    }

    std::array<CacheLevel*, 2>& parentLevels = (type == CacheLevelType::L1I) ? L1Ipath : L1Dpath; // Get the path to the parent cache levels based on the current cache level's type

    for (CacheLevel* parentLevel : parentLevels)
    {
        if (parentLevel != nullptr)
        {
            CacheLevelType parentLevelType = parentLevel->type; // Get the type of the parent cache level to determine if it matches the target cache level for write allocate requests
            if (static_cast<uint8_t>(parentLevelType) == static_cast<uint8_t>(writeAllocateTarget))
            {
                return parentLevel; // If the parent cache level type matches the target cache level for write allocate requests, return the parent cache level as the target
            }
        }
    }

    return nullptr; // If no matching cache level is found, return nullptr to indicate that there is no target cache level for write allocate requests
}

void CacheLevel::fillToL1D(CacheLine* line, const AddressInfo& addressInfo)
{
    auto MakeFillPendingRequest = [&]()
    {
        CacheRequest fillRequest = CacheRequest();
        fillRequest.address = addressInfo.address - addressInfo.offset; // adress start line
        fillRequest.dataType = TypeofData::ARRAY_64B;
        fillRequest.type = RequestType::FILL;
        fillRequest.typeofL1 = CacheLevelType::NONE;
        PendingRequest fillPendingRequest = PendingRequest();
        fillPendingRequest.line = *line;
        fillPendingRequest.request = fillRequest;

        return fillPendingRequest;
    };

    for (CacheLevel* parentLevel : L1Dpath)
    {
        if (parentLevel != nullptr)
        {
            parentLevel->schedulePendingRequest(MakeFillPendingRequest());
        }
    }
}

void CacheLevel::fillToL1I(CacheLine* line, const AddressInfo& addressInfo)
{
    auto MakeFillPendingRequest = [&]()
    {
        CacheRequest fillRequest = CacheRequest();
        fillRequest.address = addressInfo.address - addressInfo.offset; // adress start line
        fillRequest.dataType = TypeofData::ARRAY_64B;
        fillRequest.type = RequestType::FILL;
        fillRequest.typeofL1 = CacheLevelType::NONE;
        PendingRequest fillPendingRequest = PendingRequest();
        fillPendingRequest.line = *line;
        fillPendingRequest.request = fillRequest;

        return fillPendingRequest;
    };

    for (CacheLevel* parentLevel : L1Ipath)
    {
        if (parentLevel != nullptr)
        {
            parentLevel->schedulePendingRequest(MakeFillPendingRequest());
        }
    }
}

void CacheLevel::fillToL1Idouble(CacheLine* line1, CacheLine* line2, const AddressInfo& addressInfo1, const AddressInfo& addressInfo2)
{
    auto MakeFillPendingRequest1 = [&]()
    {
        CacheRequest fillRequest = CacheRequest();
        fillRequest.address = addressInfo1.address - addressInfo1.offset; // adress start line
        fillRequest.dataType = TypeofData::ARRAY_64B;
        fillRequest.type = RequestType::FILL;
        fillRequest.typeofL1 = CacheLevelType::NONE;
        PendingRequest fillPendingRequest = PendingRequest();
        fillPendingRequest.line = *line1;
        fillPendingRequest.request = fillRequest;

        return fillPendingRequest;
    };

    auto MakeFillPendingRequest2 = [&]()
    {
        CacheRequest fillRequest = CacheRequest();
        fillRequest.address = addressInfo2.address - addressInfo2.offset; // adress start line
        fillRequest.dataType = TypeofData::ARRAY_64B;
        fillRequest.type = RequestType::FILL;
        fillRequest.typeofL1 = CacheLevelType::NONE;
        PendingRequest fillPendingRequest = PendingRequest();
        fillPendingRequest.line = *line2;
        fillPendingRequest.request = fillRequest;

        return fillPendingRequest;
    };

    for (CacheLevel* parentLevel : L1Ipath)
    {
        if (parentLevel != nullptr)
        {
            parentLevel->schedulePendingRequest(MakeFillPendingRequest1());
            parentLevel->schedulePendingRequest(MakeFillPendingRequest2());
        }
    }
}

void CacheLevel::fillToL1Ddouble(CacheLine* line1, CacheLine* line2, const AddressInfo& addressInfo1, const AddressInfo& addressInfo2)
{
    auto MakeFillPendingRequest1 = [&]()
    {
        CacheRequest fillRequest = CacheRequest();
        fillRequest.address = addressInfo1.address - addressInfo1.offset; // adress start line
        fillRequest.dataType = TypeofData::ARRAY_64B;
        fillRequest.type = RequestType::FILL;
        fillRequest.typeofL1 = CacheLevelType::NONE;
        PendingRequest fillPendingRequest = PendingRequest();
        fillPendingRequest.line = *line1;
        fillPendingRequest.request = fillRequest;

        return fillPendingRequest;
    };

    auto MakeFillPendingRequest2 = [&]()
    {
        CacheRequest fillRequest = CacheRequest();
        fillRequest.address = addressInfo2.address - addressInfo2.offset; // adress start line
        fillRequest.dataType = TypeofData::ARRAY_64B;
        fillRequest.type = RequestType::FILL;
        fillRequest.typeofL1 = CacheLevelType::NONE;
        PendingRequest fillPendingRequest = PendingRequest();
        fillPendingRequest.line = *line2;
        fillPendingRequest.request = fillRequest;

        return fillPendingRequest;
    };

    for (CacheLevel* parentLevel : L1Dpath)
    {
        if (parentLevel != nullptr)
        {
            parentLevel->schedulePendingRequest(MakeFillPendingRequest1());
            parentLevel->schedulePendingRequest(MakeFillPendingRequest2());
        }
    }
}


void CacheLevel::eraseResponses(uint64_t IDfrom)
{
   
    std::vector<PendingRequest>& pendingRequests = scheduler.getPendingRequestsMutable();
    
    std::erase_if(pendingRequests,[IDfrom](const auto& pendingRequest){
        return pendingRequest.request.requestID > IDfrom;
    });
}
