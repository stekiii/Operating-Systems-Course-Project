#ifndef _timesemlist
#define _timesemlist

#include "../h/_sem.hpp"

class TimeSemList {
private:
    static _sem *head, *tail;

    static bool contains(_sem *sem);

    TimeSemList() {}
    TimeSemList& operator=(const TimeSemList&) = delete;
    ~TimeSemList() {}
public:

    static void put(_sem *sem);
    static void remove(_sem *sem);

    static void timeUpdate();
};

#endif