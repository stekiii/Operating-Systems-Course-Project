#ifndef _sleepingthreads
#define _sleepingthreads

#include "../h/_thread.hpp"

class SleepingThreads {
private:
    static _thread *head;

    static void awakeReadyThreads();

    SleepingThreads() {}
    SleepingThreads& operator=(const SleepingThreads&) = delete;
    ~SleepingThreads() {}
public:
    static void putThreadToSleep(time_t timeSleep);

    static void timeUpdate();
};

#endif
