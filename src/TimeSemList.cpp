#include "../h/TimeSemList.hpp"
#include "../h/_thread.hpp"

_sem* TimeSemList::head = nullptr;
_sem* TimeSemList::tail = nullptr;

void TimeSemList::put(_sem *sem) {
    if(contains(sem))
        return;

    if(head == nullptr)
        sem->nextTimedSem = head = tail = sem;
    else{
        tail = tail->nextTimedSem = sem;
        sem->nextTimedSem = head;
    }
}

void TimeSemList::remove(_sem *sem) {
    _sem *curr = head, *prev = tail;

    if(curr == nullptr)
        return;

    do{
        if(curr == sem){
            if(curr == prev){
                head = tail = nullptr;
            }
            else{
                prev->nextTimedSem = curr->nextTimedSem;
                if(head == curr)
                    head = curr->nextTimedSem;
            }

            curr->nextTimedSem = nullptr;

            break;
        }

        prev = curr;
        curr = curr->nextTimedSem;
    } while (curr != head);

    return;
}

bool TimeSemList::contains(_sem *sem) {
    _sem *curr = head;

    if(curr == nullptr)
        return false;

    do{
        if(curr == sem)
            return true;
        curr = curr->nextTimedSem;
    } while (curr != head);

    return false;
}

void TimeSemList::timeUpdate() {
    if(head != nullptr) {
        _sem* curr = head;
        do {
            _thread* thread = curr->blockedHead;
            _thread* nextThread = nullptr;

            if(thread != nullptr) {
                do {
                    nextThread = thread->nextBlocked;

//                            if(thread->nextBlocked != thread)
//                                nextThread = thread->nextBlocked;
//                            else

                    if (thread->timeWait == 1) {
                        curr->timeoutUnblock(thread);
                    } else if (thread->timeWait != 0) {
                        --thread->timeWait;
                    }

                    thread = nextThread;
                } while (curr->blockedHead != nullptr && thread != curr->blockedHead);
            }

            curr = curr->nextTimedSem;
        } while (curr != head);
    }
}
