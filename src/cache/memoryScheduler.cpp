#include "cache/memoryScheduler.hpp"    
#include "bus.hpp"
#include "cache/cacheManager.hpp"


void MemoryScheduler::scheduleMemoryRequest(CacheRequest&& request)
{
    DEBUG_LOG(debugLog("richeista inserita in ram"));
    PendingRequest pendingRequest = PendingRequest(); // Create a new pending memory request to be scheduled for processing by the memory scheduler
    pendingRequest.request = request;   
    pendingRequest.remainingLatency = memoryLatency; // Set the remaining latency for the memory request based on the specified memory latency
    pendingRequest.state = RequestState::WAITING_LATENCY; // Set the initial state of the memory request to WAITING_LATENCY to indicate that it is waiting for the specified memory latency before being processed
    memoryRequestQueue.push_back(pendingRequest); // Add the pending memory request to the queue of pending requests to be processed by the memory scheduler
}

void MemoryScheduler::schedulePendingRequest(PendingRequest&& pendingRequest)
{
    pendingRequest.remainingLatency = memoryLatency; // Set the remaining latency for the pending request based on the specified memory latency
    pendingRequest.state = RequestState::WAITING_LATENCY; // Set the initial state of the pending request to WAITING_LATENCY to indicate that it is waiting for the specified memory latency before being processed
    memoryRequestQueue.push_back(pendingRequest); // Add the pending request to the queue of pending requests to be processed by the memory scheduler
}

void MemoryScheduler::processMemoryRequests()
{
    for (auto it = memoryRequestQueue.begin(); it != memoryRequestQueue.end();)
    {
        PendingRequest& pendingRequest = *it;

        if (pendingRequest.state == RequestState::WAITING_LATENCY) // If the pending request is in the WAITING_LATENCY state
        {
            if (pendingRequest.remainingLatency > 0) // If there is remaining latency for the pending request
            {
                --pendingRequest.remainingLatency; // Decrement the remaining latency for the pending request
            }
            if (pendingRequest.remainingLatency == 0) // If the remaining latency for the pending request has reached zero
            {
                pendingRequest.state = RequestState::READY_TO_PROCESS; // Set the state of the pending request to READY_TO_PROCESS to indicate that it is ready to be processed by the memory scheduler
            }
        }

        if (pendingRequest.state == RequestState::READY_TO_PROCESS) // If the pending request is in the READY_TO_PROCESS state
        {   
            processMemoryRequest(std::move(pendingRequest)); // Process the memory request using the processMemoryRequest function, which will handle the actual processing of the memory request based on its type and data
            it = memoryRequestQueue.erase(it); // Remove the processed memory request from the queue of pending requests
        }
        else
            ++it; // Move to the next pending request in the queue if the current request is not ready to be processed
    }
    
}

void MemoryScheduler::processMemoryRequest(PendingRequest&& pendingRequest)
{
    DEBUG_LOG(debugLog("esecuzione ram richeista:" + std::to_string(pendingRequest.request.requestID)));
    CacheRequest& originalRequest = pendingRequest.request; // Get the cache request from the pending request to be processed by the memory scheduler
    LineData readResponse;

    //calculating the adress for the start of the line
    uint64_t lineAddress = originalRequest.address & ~(CACHE_LINE_SIZE - 1); //BITMASK FOR REMOVING 6BITS FINALS TAHT RAPPRESENTS THE OFFSET

    

    switch (originalRequest.type) // Process the memory request based on its type (READ or WRITE) and handle the data accordingly
    {
        case RequestType::READ:
        {
            DEBUG_LOG(debugLog("lettura ram"));
            readResponse = bus.getMemory().read(lineAddress);
            
            DEBUG_LOG(debugLog("lettura ram completata"));

                auto makeFillPending =[&](CacheLevel& level) ->PendingRequest
                {
                    auto fillRequest = CacheRequest();
                    fillRequest.address = lineAddress;
                    fillRequest.dataType = TypeofData::ARRAY_64B;
                    fillRequest.type = RequestType::FILL;

                    CacheLine line = CacheLine();
                    line.data = readResponse;
                    line.tag = level.getController().decodeAddress(lineAddress).tag;

                    auto fillPendingRequest = PendingRequest();
                    fillPendingRequest.line= line;
                    fillPendingRequest.request = fillRequest;

                    return fillPendingRequest;

                };

                CacheManager& cacheManager = bus.getCPU().getCacheManager();
              

                cacheManager.getL3Cache().schedulePendingRequest(makeFillPending(cacheManager.getL3Cache()));

        
                cacheManager.getL2Cache().schedulePendingRequest(makeFillPending(cacheManager.getL2Cache()));

                switch (originalRequest.typeofL1)
                {
                    
                    case CacheLevelType::L1D:
                        cacheManager.getL1DCache().schedulePendingRequest(makeFillPending(cacheManager.getL1DCache()));
                        break;
                    case CacheLevelType::L1I:
                        cacheManager.getL1ICache().schedulePendingRequest(makeFillPending(cacheManager.getL1ICache()));
                        break;
                    default:
                        break;
                }
                
                //sending to L1 also teh original request to hit and responde to cpu
                
                switch (originalRequest.typeofL1)
                {
                case CacheLevelType::L1D:
                    cacheManager.getL1DCache().schedulePendingRequest(std::move(pendingRequest));
                    break;
                case CacheLevelType::L1I:
                    cacheManager.getL1ICache().schedulePendingRequest(std::move(pendingRequest));
                    break;
                default:
                    break;
                }

                DEBUG_LOG(debugLog("invio originale"));

            break;
        }
        case RequestType::READ_MEMORY_FOR_WRITE_MISS:
        {
            readResponse = bus.getMemory().read(lineAddress);
           
                auto fillRequest = CacheRequest();
                fillRequest.address = lineAddress;
                fillRequest.dataType = TypeofData::ARRAY_64B;
                fillRequest.type = RequestType::FILL;


                CacheLine line = CacheLine();
                line.data = readResponse;
                
                line.tag = bus.getCPU().getCacheManager().getL3Cache().getController().decodeAddress(lineAddress).tag;

                auto fillPendingRequest = PendingRequest();
                fillPendingRequest.request = fillRequest;
                fillPendingRequest.line = line;

                auto makefillPending = [&](CacheLevel& level) ->PendingRequest
                {
                    auto fillRequest = CacheRequest();
                    fillRequest.address = lineAddress;
                    fillRequest.dataType = TypeofData::ARRAY_64B;
                    fillRequest.type = RequestType::FILL;

                    CacheLine line = CacheLine();
                    line.data = readResponse;
                    line.tag = level.getController().decodeAddress(lineAddress).tag;

                    auto fillPendingRequest = PendingRequest();
                    fillPendingRequest.line= line;
                    fillPendingRequest.request = fillRequest;

                    return fillPendingRequest;

                };
                DEBUG_LOG(debugLog("invio fill L3"));
                
                CacheLevelType targetLevel = originalRequest.writeAllocateTarget;
                CacheLevelType L1Type = originalRequest.typeofL1;

                if(static_cast<uint8_t>(targetLevel) <= static_cast<uint8_t>(CacheLevelType::L3))
                {
                    bus.getCPU().getCacheManager().getL3Cache().schedulePendingRequest(makefillPending(bus.getCPU().getCacheManager().getL3Cache()));

                }
                if(static_cast<uint8_t>(targetLevel) <= static_cast<uint8_t>(CacheLevelType::L2))
                {
                    bus.getCPU().getCacheManager().getL2Cache().schedulePendingRequest(makefillPending(bus.getCPU().getCacheManager().getL2Cache()));

                }

                originalRequest.type = RequestType::WRITE;
                DEBUG_LOG(debugLog("invio richiesta originale"));
                switch(targetLevel)
                {
                    case CacheLevelType::L1D:
                        bus.getCPU().getCacheManager().getL1DCache().schedulePendingRequest(makefillPending(bus.getCPU().getCacheManager().getL1DCache()));
                        bus.getCPU().getCacheManager().getL1DCache().schedulePendingRequest(std::move(pendingRequest));
                        break;
                    case CacheLevelType::L1I:
                        bus.getCPU().getCacheManager().getL1ICache().schedulePendingRequest(makefillPending(bus.getCPU().getCacheManager().getL1ICache()));
                        bus.getCPU().getCacheManager().getL1ICache().schedulePendingRequest(std::move(pendingRequest));
                        break;
                    case CacheLevelType::L2:
                        bus.getCPU().getCacheManager().getL2Cache().schedulePendingRequest(std::move(pendingRequest));
                        break;
                    case CacheLevelType::L3:
                        bus.getCPU().getCacheManager().getL3Cache().schedulePendingRequest(std::move(pendingRequest));
                        break;
                    default:
                        break;
                }


                
            break;
        }
        case RequestType::WRITE:
        {
            const uint64_t offset = originalRequest.address - lineAddress;
            const size_t byteCount = static_cast<size_t>(originalRequest.dataType);

            if (offset + byteCount <= CACHE_LINE_SIZE)
            {
                LineData line = bus.getMemory().read(lineAddress);
                std::memcpy(line.data() + offset, originalRequest.data.data(), byteCount);
                bus.getMemory().write(lineAddress, line);
            }
            else
            {
                const size_t firstByteCount = CACHE_LINE_SIZE - offset;
                LineData firstLine = bus.getMemory().read(lineAddress);
                std::memcpy(firstLine.data() + offset, originalRequest.data.data(), firstByteCount);
                bus.getMemory().write(lineAddress, firstLine);

                const uint64_t nextLineAddress = lineAddress + CACHE_LINE_SIZE;
                LineData nextLine = bus.getMemory().read(nextLineAddress);
                std::memcpy(nextLine.data(), originalRequest.data.data() + firstByteCount, byteCount - firstByteCount);
                bus.getMemory().write(nextLineAddress, nextLine);
            }

            //gestire in futuro errori

            break;
        }

        case RequestType::WRITE_NO_ALLOCATE_MEMORY:
        {
            const uint64_t offset = originalRequest.address - lineAddress;
            const size_t byteCount = static_cast<size_t>(originalRequest.dataType);

            if (offset + byteCount <= CACHE_LINE_SIZE)
            {
                LineData line = bus.getMemory().read(lineAddress);
                std::memcpy(line.data() + offset, originalRequest.data.data(), byteCount);
                bus.getMemory().write(lineAddress, line);
            }
            else
            {
                const size_t firstByteCount = CACHE_LINE_SIZE - offset;
                LineData firstLine = bus.getMemory().read(lineAddress);
                std::memcpy(firstLine.data() + offset, originalRequest.data.data(), firstByteCount);
                bus.getMemory().write(lineAddress, firstLine);

                const uint64_t nextLineAddress = lineAddress + CACHE_LINE_SIZE;
                LineData nextLine = bus.getMemory().read(nextLineAddress);
                std::memcpy(nextLine.data(), originalRequest.data.data() + firstByteCount, byteCount - firstByteCount);
                bus.getMemory().write(nextLineAddress, nextLine);
            }

            //call callback if present
            if (originalRequest.callback != nullptr)
            {
                originalRequest.callback(originalRequest.callbackContext);
            }
            MaxCPUInstructionLength response{};
            bus.getCPU().cacheResponseQueue[originalRequest.requestID] = std::move(response); // Add the completed request to the CPU's cache response queue for further processing by the CPU

            break;
        }
        
        case RequestType::WRITE_BACK:
        {
            bus.getMemory().write(lineAddress, pendingRequest.line.data);
            break;
        }
        default:
            break;
    }

    
}


void MemoryScheduler::eraseResponses(uint64_t IDfrom)
{
    std::erase_if(memoryRequestQueue, [IDfrom](const auto& pendingRequest) {
            return pendingRequest.request.requestID > IDfrom;
    } );
}