#include "../h/syscall_cpp.hpp"
#include "../h/_thread.hpp"

void *operator new(size_t size) {
    return mem_alloc(size);
}

void *operator new[](size_t size) {
    return mem_alloc(size);
}

void operator delete(void *addr) {
    mem_free(addr);
}

void operator delete[](void *addr) {
    mem_free(addr);
}

Thread::Thread(void (*body)(void *), void *arg) : body(body), arg(arg) {}

Thread::~Thread() {
    while (!myHandle->isFinished())
        dispatch();
    delete myHandle;
}

int Thread::start() {
    return thread_create(&myHandle, body, arg);
}

void Thread::dispatch() {
    thread_dispatch();
}

int Thread::sleep(time_t time){
    return time_sleep(time);
}

Thread::Thread() : body(runWrapper), arg(this) {}


void Thread::runWrapper(void *thread) {
    if(thread)
        ((Thread*)thread)->run();
}

bool Thread::isTerminated(Thread *thread) {
    return thread->myHandle->isTerminated();
}

void Thread::terminateThread(Thread *thread) {
    thread->myHandle->setTerminated(true);
}

bool Thread::isFinished() {
    return myHandle->isFinished();
}

Semaphore::Semaphore(unsigned int init) {
    sem_open(&myHandle, init);
}

Semaphore::~Semaphore() {
    delete myHandle;
}

int Semaphore::wait() {
    return sem_wait(myHandle);
}

int Semaphore::signal() {
    return sem_signal(myHandle);
}

int Semaphore::timedWait(time_t timeout) {
    return sem_timedwait(myHandle, timeout);
}

int Semaphore::tryWait() {
    return sem_trywait(myHandle);
}

char Console::getc() {
    return ::getc();
}

void Console::putc(char c) {
    ::putc(c);
}

void PeriodicThread::terminate() {
    terminateThread(this);
}

PeriodicThread::PeriodicThread(time_t period) : Thread(), period(period) {}

void PeriodicThread::run()  {
    while (!isTerminated(this)) {
        periodicActivation();
        sleep(period);
    }
}
