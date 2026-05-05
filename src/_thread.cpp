#include "../h/_thread.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_cpp.hpp"
#include "../h/_console.hpp"

_thread *_thread::running = nullptr;
time_t _thread::timeSliceCounter = 0;
bool _thread::kernelFinished = false;

_thread *_thread::createThread(Body body, void* arg, void* stack_space) {
    return new _thread(body, arg, stack_space);
}

void _thread::dispatch() {
    _thread *old = running;
    if (!old->isFinished() && old != Scheduler::idleThreadHandle)
        Scheduler::put(old);

    running = Scheduler::get();

    _thread::contextSwitch(&old->context, &running->context);
}

void _thread::threadWrapper() {
    if(running->body != cOutBody){ //&& running->body != idleBody) {
        Riscv::mc_sstatus(Riscv::SSTATUS_SPP);
        Riscv::ms_sstatus(Riscv::SSTATUS_SPIE);
    }
    else
        Riscv::mc_sstatus(Riscv::SSTATUS_SPIE);
//        Riscv::mc_sstatus(Riscv::SSTATUS_SPIE);

    Riscv::popSppSpie();
    running->body(running->arg);
    running->setFinished(true);
    thread_exit();
}

void _thread::idleBody(void *) {
    while (true)
        Thread::dispatch();
}

void _thread::cOutBody(void *) {
    while (!kernelFinished || _console::outputBuffer->getCount() != 0){
        while(*((char*)CONSOLE_STATUS) & CONSOLE_TX_STATUS_BIT){
//            if(_console::outputBuffer->getCount() == 0 && kernelFinished)
//                break;
            char c = _console::outputBuffer->get();
            if(c == 255)
                break;
            *((char*)CONSOLE_TX_DATA) = c;
        }
        if(!kernelFinished)
            Thread::dispatch();
    }
}
