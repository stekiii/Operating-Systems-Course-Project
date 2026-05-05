#ifndef __sem
#define __sem

#include "../h/MemoryAllocator.hpp"
class _thread;

class _sem{
public:
    void* operator new(size_t size){
        size_t numOfBlocks = (size + sizeof(BlockHeader) + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
        return MemoryAllocator::mem_alloc(numOfBlocks);
    }
    void* operator new[](size_t size){
        size_t numOfBlocks = (size + sizeof(BlockHeader) + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
        return MemoryAllocator::mem_alloc(numOfBlocks);
    }
//    void operator delete(void* addr){
//        MemoryAllocator::mem_free(addr);
//    }
//    void operator delete[](void* addr){
//        MemoryAllocator::mem_free(addr);
//    }

    ~_sem();
    friend class Riscv;

    static _sem* createSemaphore(uint32 initialValue = 1);

    int wait();
    int signal();

    long getValue() const { return value; }
    void setValue(long newValue) { value = newValue; }

    int close();

//protected:
    void block();
    void unblock();

    void timeoutUnblock(_thread* thread);

private:
    explicit _sem(uint32 initialValue) : value(initialValue), numOfBlocked(0), blockedHead(nullptr), blockedTail(
            nullptr), closed(false), numOfTimedBlocked(0), nextTimedSem(nullptr) {}

    long value;
    uint64 numOfBlocked;
    _thread *blockedHead, *blockedTail;
    bool closed;

    friend class TimeSemList;
    uint64 numOfTimedBlocked;
    _sem *nextTimedSem;
};

#endif
