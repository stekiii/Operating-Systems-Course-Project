#ifndef __thread
#define __thread

#include "../lib/hw.h"
#include "MemoryAllocator.hpp"
#include "Scheduler.hpp"
#include "_sem.hpp"

class _thread{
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

    ~_thread() {
        delete[] stack;
    }

    bool isFinished() const { return finished; }
    void setFinished(bool value) { finished = value; }

    bool isTerminated() const { return terminated; }
    void setTerminated(bool value) { terminated = value; }

    uint64 getTimeSlice() const { return timeSlice; }

    using Body = void (*)(void*);

    static _thread *createThread(Body body, void* arg = nullptr, void* stack_space = nullptr);

    static _thread *running;

    static void idleBody(void*);
    static void cOutBody(void*);

    static bool kernelFinished;

private:
    explicit _thread(Body body, void* arg, void* stack_space, time_t timeSlice = DEFAULT_TIME_SLICE) :
    body(body),
    arg(arg),
    stack((uint64*) stack_space),
    context({
        (uint64) threadWrapper,
        stack != nullptr ? (uint64) &stack[DEFAULT_STACK_SIZE] : 0,
        0,
        0
    }),
    timeSlice(timeSlice),
    finished(false), terminated(false), nextReady(nullptr), nextBlocked(nullptr), timeWait(0), timedOut(false), nextSleeping(nullptr), timeSleep(0) {
        if (body != nullptr && body != idleBody) { Scheduler::put(this); }
    }

    struct Context {
        uint64 ra;
        uint64 sp;
        uint64 sepc;
        uint64 sstatus;
    };

    Body body;
    void* arg;
    uint64 *stack;
    Context context;
    time_t timeSlice;
    bool finished;

    bool terminated;

    friend class Scheduler;
    _thread* nextReady;

    friend class _sem;
    friend class TimeSemList;
    _thread* nextBlocked;
    time_t timeWait;
    bool timedOut;

    friend class SleepingThreads;
    _thread* nextSleeping;
    time_t timeSleep;

    static void contextSwitch(Context *oldContext, Context *runningContext);

    friend class Riscv;
    static void dispatch();

    static void threadWrapper();

    static time_t timeSliceCounter;
};

#endif
