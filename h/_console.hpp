#ifndef __console
#define __console

#include "_sem.hpp"

static const uint32 DEFAULT_BOUNDED_BUFFER_SIZE = 64;

class _boundedBuffer{
public:
    _boundedBuffer(char* buffer, uint32 bufferSize, _sem* itemAvailable, _sem* spaceAvailable) : head(0), tail(0), count(0), bufferSize(bufferSize),
                       buffer(buffer),
                       itemAvailable(itemAvailable),
                       spaceAvailable(spaceAvailable) {}
    char get ();
    void put (char elem);
    uint64 getCount();
    uint64 getBufferSize();
    void close();
    ~_boundedBuffer();
private:
    uint64 head, tail, count;
    uint32 bufferSize;
    char *buffer;
    _sem *itemAvailable, *spaceAvailable;
};

class _console{
public:
    static void initConsole();
    static _boundedBuffer *inputBuffer, *outputBuffer;
//    static _thread* cOutThreadHandle;
private:
    _console() {}
    _console& operator=(const _console&) = delete;
    ~_console() {}
};

#endif
