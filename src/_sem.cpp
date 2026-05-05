#include "../h/_sem.hpp"
#include "../h/_thread.hpp"
#include "../h/Scheduler.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_cpp.hpp"

enum{
    SEMDEAD = -1,
    TIMEDOUT = -2
};

_sem *_sem::createSemaphore(uint32 initialValue) {
    return new _sem(initialValue);
}

int _sem::wait() {
//    bool volatile isClosed = closed;

    if (closed)
        return SEMDEAD;

    if (--value < 0) {
        ++numOfBlocked;
        block();
//        isClosed = closed;
        --numOfBlocked;
    }

    if (closed)
        return SEMDEAD;

    if (_thread::running->timedOut) {
        _thread::running->timedOut = false;
        return TIMEDOUT;
    }
    else
        _thread::running->timeWait = 0;

    return 0;
}

int _sem::signal() {
    if(closed)
        return -1;

    if(++value <= 0)
        unblock();

    return 0;
}

void _sem::block() {
    if(blockedHead == nullptr)
        _thread::running->nextBlocked = blockedHead = blockedTail = _thread::running;
    else{
        blockedTail = blockedTail->nextBlocked = _thread::running;
        _thread::running->nextBlocked = blockedHead;
    }

    _thread *old = _thread::running;
    _thread::running = Scheduler::get();
    _thread::contextSwitch(&old->context, &_thread::running->context);
}

void _sem::unblock() {
//    if(blockedHead == nullptr)
//        return;
    _thread* thread = blockedHead;
    if(blockedHead->nextBlocked == blockedHead)
        blockedHead = blockedTail = nullptr;
    else {
        blockedTail->nextBlocked = blockedHead->nextBlocked;
        blockedHead = blockedHead->nextBlocked;
    }

    if(thread->timeWait > 0)
        thread->timeWait = 0;

    thread->nextBlocked = nullptr;

    Scheduler::put(thread);
}

int _sem::close() {
    if (closed)
        return -1;

    closed = true;

    while (blockedHead != nullptr) {
        ++value;
        unblock();
    }

    return 0;
}

_sem::~_sem() {
    sem_close(this);

    while (numOfBlocked > 0)
        thread_dispatch();

    /*close();

    while (numOfBlocked > 0)
        _thread::dispatch();*/
}

void _sem::timeoutUnblock(_thread *thread) { // pretpostavka -> semafor sadrzi nit u listi
    _thread *curr = blockedHead, *prev = blockedTail;

    if(curr == nullptr)
        return;

    do{
        if(curr == thread){
            if(curr == prev){
                blockedHead = blockedTail = nullptr;
            }
            else{
                prev->nextBlocked = curr->nextBlocked;
                if(blockedHead == curr)
                    blockedHead = curr->nextBlocked;
                if(blockedTail == curr)
                    blockedTail = prev;
            }

            curr->nextBlocked = nullptr;

            break;
        }

        prev = curr;
        curr = curr->nextBlocked;
    } while (curr != blockedHead);

    thread->timeWait = 0;
    thread->timedOut = true;
    ++value;

    Scheduler::put(thread);
}
