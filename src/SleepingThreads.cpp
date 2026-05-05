#include "../h/SleepingThreads.hpp"

_thread* SleepingThreads::head = nullptr;

void SleepingThreads::awakeReadyThreads() {
    _thread *curr = head;
    while (curr && curr->timeSleep == 0){
        Scheduler::put(curr);

        curr = curr->nextSleeping;
        head->nextSleeping = nullptr;
        head = curr;
    }
}

void SleepingThreads::putThreadToSleep(time_t timeSleep) {
    /*
    _thread::running->timeSleep = timeSleep;
    head->nextSleeping = nullptr;
    if(!head)
        head = _thread::running;
    else{
        time_t relTime = timeSleep;
        _thread *curr = head, *prev = nullptr;

        for (; curr; relTime -= curr->timeSleep, prev = curr, curr = curr->nextSleeping) {
            if (relTime <= curr->timeSleep) {
                if(prev)
                    prev->nextSleeping = _thread::running;
                else
                    head = _thread::running;

                _thread::running->timeSleep = relTime;
                _thread::running->nextSleeping = curr;

                break;
            }
        }
    }*/

    time_t relTime = timeSleep;
    _thread *curr = head, *prev = nullptr;

    for (; curr && relTime > curr->timeSleep; relTime -= curr->timeSleep, prev = curr, curr = curr->nextSleeping);

    if(prev)
        prev->nextSleeping = _thread::running;
    else
        head = _thread::running;

    _thread::running->timeSleep = relTime;
    _thread::running->nextSleeping = curr;

    if(curr)
        curr->timeSleep -= relTime;

    _thread *old = _thread::running;
    _thread::running = Scheduler::get();
    _thread::contextSwitch(&old->context, &_thread::running->context);
}

void SleepingThreads::timeUpdate() {
    if(head == nullptr)
        return;

    if(--head->timeSleep)
        return;

    awakeReadyThreads();
}
