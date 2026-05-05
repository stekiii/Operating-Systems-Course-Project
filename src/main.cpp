#include "../lib/hw.h"
#include "../h/_thread.hpp"
#include "../test/printing.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_c.hpp"
#include "../h/syscall_cpp.hpp"
#include "../h/_console.hpp"

_thread* mainThreadHandle;
Thread* cOutThread;

void kernelInitialization() {
    MemoryAllocator::initMem();
    Riscv::w_stvec((uint64) Riscv::supervisorTrap);
    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);

    thread_create(&mainThreadHandle, nullptr, nullptr);
    thread_create(&Scheduler::idleThreadHandle, _thread::idleBody, nullptr);
    _console::initConsole();
    cOutThread = new Thread(_thread::cOutBody, nullptr);
    cOutThread->start();
//    thread_create(&_console::cOutThreadHandle, _thread::cOutBody, nullptr);
}

void kernelFinish() {

    _thread::kernelFinished = true;

    _console::outputBuffer->close();
    _console::inputBuffer->close();

    delete cOutThread;

    delete _console::outputBuffer;
    _console::outputBuffer = nullptr;
    delete _console::inputBuffer;
    _console::inputBuffer = nullptr;
    cOutThread = nullptr;

    delete Scheduler::idleThreadHandle;
    Scheduler::idleThreadHandle = nullptr;
    delete mainThreadHandle;
    mainThreadHandle = nullptr;
}

extern void userMain();


int main() {

    kernelInitialization();

    userMain();

    kernelFinish();

    return 0;
}