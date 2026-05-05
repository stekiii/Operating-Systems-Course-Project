#include "../h/_console.hpp"

_boundedBuffer* _console::inputBuffer = nullptr;
_boundedBuffer* _console::outputBuffer = nullptr;

void _console::initConsole() {
    static bool initialized = false;

    if(!initialized) {
        inputBuffer = new _boundedBuffer(new char[DEFAULT_BOUNDED_BUFFER_SIZE], DEFAULT_BOUNDED_BUFFER_SIZE, _sem::createSemaphore(0), _sem::createSemaphore(DEFAULT_BOUNDED_BUFFER_SIZE));
        outputBuffer = new _boundedBuffer(new char[DEFAULT_BOUNDED_BUFFER_SIZE], DEFAULT_BOUNDED_BUFFER_SIZE, _sem::createSemaphore(0), _sem::createSemaphore(DEFAULT_BOUNDED_BUFFER_SIZE));
    }
}

//_thread* _console::cOutThreadHandle = nullptr;

char _boundedBuffer::get() {
    if(itemAvailable->wait() == -1 && getCount() == 0)
        return -1;
    char elem = buffer[head];
    head = (head + 1) % bufferSize;
    --count;
    spaceAvailable->signal();
    return elem;
}

void _boundedBuffer::put(char elem) {
    spaceAvailable->wait();
    buffer[tail] = elem;
    tail = (tail + 1) % bufferSize;
    ++count;
    itemAvailable->signal();
}

uint64 _boundedBuffer::getCount() {
    return count;
}

uint64 _boundedBuffer::getBufferSize() {
    return bufferSize;
}

_boundedBuffer::~_boundedBuffer() {
    delete itemAvailable;
    delete spaceAvailable;
    delete buffer;
}

void _boundedBuffer::close() {
    itemAvailable->close();
    spaceAvailable->close();
}
