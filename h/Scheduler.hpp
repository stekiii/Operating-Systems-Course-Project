#ifndef _scheduler
#define _scheduler

class _thread;

class Scheduler {
private:
    static _thread *head, *tail;

    Scheduler() {}
    Scheduler& operator=(const Scheduler&) = delete;
    ~Scheduler() {}
public:
    static _thread *get();
    static void put(_thread *thread);

    static _thread* idleThreadHandle;
};

#endif
