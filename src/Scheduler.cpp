#include "../h/Scheduler.hpp"
#include "../h/_thread.hpp"
#include "../h/riscv.hpp"

// List<TCB> Scheduler::readyThreadQueue;
_thread* Scheduler::head = nullptr;
_thread* Scheduler::tail = nullptr;
_thread* Scheduler::idleThreadHandle = nullptr;

_thread *Scheduler::get() {
    _thread::timeSliceCounter = 0;

    if(head == nullptr)
        return idleThreadHandle;
//        return nullptr;
    _thread* thread = head;

    if(head->nextReady == head)
        head = tail = nullptr;
    else {
        tail->nextReady = head->nextReady;
        head = head->nextReady;
    }

    thread->nextReady = nullptr;

    return thread;
//    return readyThreadQueue.removeFirst();
}

void Scheduler::put(_thread *thread) {
    if(head == nullptr)
        thread->nextReady = head = tail = thread;
    else{
        tail = tail->nextReady = thread;
        thread->nextReady = head;
    }
//    readyThreadQueue.addLast(_thread);
}
