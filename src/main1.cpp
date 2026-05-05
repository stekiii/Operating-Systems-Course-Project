/*
#include "../lib/hw.h"
#include "../h/_thread.hpp"
#include "../h/workers.hpp"
#include "../h/print.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_c.hpp"
#include "../h/syscall_cpp.hpp"

_thread* mainThreadHandle;

void kernelInitialization() {
    MemoryAllocator::initMem();
    Riscv::w_stvec((uint64) Riscv::supervisorTrap);
    //    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);

    thread_create(&mainThreadHandle, nullptr, nullptr);
    thread_create(&Scheduler::idleThreadHandle, _thread::idleBody, nullptr);
}

void kernelFinish() {
    delete Scheduler::idleThreadHandle;
    delete mainThreadHandle;
}

int main() {
    */
/*const char* ptr2 = (const char *) ((char *) HEAP_START_ADDR - (char *) HEAP_END_ADDR);
    __putc(*(char*)ptr2);
    char a;
    while (1){
        a = __getc();
        __putc(a+ ' ');
        if(a == '0')
            break;
    }*//*


    */
/*Riscv::w_stvec((uint64) Riscv::supervisorTrap);

    MemoryAllocator::initMem();

    _thread * coroutines[3];

    coroutines[0] = _thread::createThread(nullptr);
    _thread::running = coroutines[0];

    coroutines[1] = _thread::createThread(workerBodyA);
    printString("CoroutineA created\n");
    coroutines[2] = _thread::createThread(workerBodyB);
    printString("CoroutineB created\n");

    while (!(coroutines[1]->isFinished() &&
             coroutines[2]->isFinished())) {
        _thread::yield();
    }

    for (auto &coroutine: coroutines)
    {
        delete coroutine;
    }
    printString("Finished\n");*//*


    kernelInitialization();

    Thread* threads[4];

//    threads[0] = new Thread(nullptr, nullptr);
//    threads[0]->start();

    threads[0] = new Thread(workerBodyA, nullptr);
    threads[0]->start();
    printString("ThreadA created\n");
    threads[1] = new Thread(workerBodyB, nullptr);
    threads[1]->start();
    printString("ThreadB created\n");
    threads[2] = new Thread(workerBodyC, nullptr);
    threads[2]->start();
    printString("ThreadC created\n");
    threads[3] = new Thread(workerBodyD, nullptr);
    threads[3]->start();
    printString("ThreadD created\n");

    for (auto thread : threads)
    {
        delete thread;
    }

    printString("Finished\n");

    */
/*MemoryAllocator::initMem();
    Riscv::w_stvec((uint64) Riscv::supervisorTrap);
    Riscv::mc_sstatus(Riscv::SSTATUS_SIE);

    _thread::running = _thread::createThread(nullptr);


    uint64 a = 1, b = 5;

    printInteger(a);
    printInteger(b);

    __asm__ volatile ("mv a0, %0" : : "r" (a));
    __asm__ volatile ("mv a1, %0" : : "r" (b));

    __asm__ volatile ("ecall");

    __asm__ volatile ("mv %0, a0" : "=r" (a));
    __asm__ volatile ("mv %0, a1" : "=r" (b));

    __putc('\n');
    printInteger(a);
    printInteger(b);

    delete _thread::running;*//*


    */
/*    Riscv::w_stvec((uint64) Riscv::supervisorTrap);
    MemoryAllocator::initMem();

    int* niz = new int[20]{};
    printString("Kreiran int niz\n");

    uint64 *uint64niz  = new uint64[30]{};
    printString("Kreiran uint64 niz\n");

    List<int>* nizList = new List<int>[10]{};
    printString("Kreiran List niz\n");

    delete[] niz;
    printString("Obrisan int niz\n");
    delete[] nizList;
    printString("Obrisan List niz\n");
    delete[] uint64niz;
    printString("Obrisan uint64 niz\n");*//*


    kernelFinish();

    return 0;
}*/
