#include "../h/riscv.hpp"
#include "../h/_thread.hpp"
#include "../h/_sem.hpp"
#include "../h/syscall_c.hpp"
#include "../test/printing.hpp"
#include "../h/_console.hpp"
#include "../h/TimeSemList.hpp"
#include "../h/SleepingThreads.hpp"

void Riscv::popSppSpie() {
    __asm__ volatile ("csrw sepc, ra");
//    mc_sstatus(SSTATUS_SPP); //__asm__ volatile ("csrc sstatus, %0" : : "r" (0x100));
    __asm__ volatile ("sret");
}

void Riscv::handleSupervisorTrap() {
    uint64 volatile par1, par2, par3, par4, systemCallCode;
    __asm__ volatile ("mv %0, a0" : "=r" (systemCallCode));
    __asm__ volatile ("mv %0, a1" : "=r" (par1));
    __asm__ volatile ("mv %0, a2" : "=r" (par2));
    __asm__ volatile ("mv %0, a3" : "=r" (par3));
    __asm__ volatile ("mv %0, a4" : "=r" (par4));
    uint64 volatile scause = r_scause();

    switch (scause) {
        case ENV_CALL_U_MODE:
        case ENV_CALL_S_MODE: {
            uint64 volatile sepc = r_sepc() + 4;
            w_sepc(sepc);

            switch (systemCallCode) {
                case MEM_ALLOC: {
                    uint64 volatile addr = (uint64) MemoryAllocator::mem_alloc(par1);
                    __asm__ volatile ("mv a0, %0" : : "r" (addr));

                    break;
                }
                case MEM_FREE: {
                    uint64 volatile status = (uint64) MemoryAllocator::mem_free((void *) par1);
                    __asm__ volatile ("mv a0, %0" : : "r" (status));

                    break;
                }
                case THREAD_CREATE: {
                    *((thread_t*) par1) = _thread::createThread((_thread::Body) par2, (void *) par3, (void *) par4);

                    if (*((thread_t*) par1) == nullptr)
                        __asm__ volatile ("mv a0, %0" : : "r" (-1));
                    else {
                        __asm__ volatile ("mv a0, %0" : : "r" (0));
                        if(_thread::running == nullptr)
                            _thread::running = *((thread_t*) par1);
                    }

                    break;
                }
                case THREAD_EXIT: {
/*                    uint64 volatile status = MemoryAllocator::mem_free(_thread::running->stack);

                    if(status != 0) {
                        __asm__ volatile ("mv a0, %0" : : "r" (status));
                        return;
                    }

                    _thread::running->stack = nullptr;*/

                    if(_thread::running == nullptr){
                        __asm__ volatile ("mv a0, %0" : : "r" (-1));
                        break;
                    }

                    _thread::running->setFinished(true);
//                    _thread::timeSliceCounter = 0;
                    _thread::dispatch();

                    __asm__ volatile ("mv a0, %0" : : "r" (-1));

                    break;
                }
                case THREAD_DISPATCH: {
//                    _thread::timeSliceCounter = 0;
                    _thread::dispatch();

                    break;
                }
                case SEM_OPEN: {
                    *((sem_t*) par1) = _sem::createSemaphore(par2);

                    if (*((sem_t*) par1) == nullptr)
                        __asm__ volatile ("mv a0, %0" : : "r" (-1));
                    else
                        __asm__ volatile ("mv a0, %0" : : "r" (0));

                    break;
                }
                case SEM_CLOSE: {
                    if((sem_t) par1 == nullptr){
                        __asm__ volatile ("mv a0, %0" : : "r" (-1));
                        break;
                    }

                    uint64 volatile status = ((sem_t) par1)->close();

                    if(status == 0)
                        TimeSemList::remove((sem_t) par1);

                    __asm__ volatile ("mv a0, %0" : : "r" (status));

                    break;
                }
                case SEM_WAIT: {
                    if((sem_t) par1 == nullptr){
                        __asm__ volatile ("mv a0, %0" : : "r" (-3));
                        break;
                    }

                    uint64 volatile status = ((sem_t) par1)->wait();

                    __asm__ volatile ("mv a0, %0" : : "r" (status));

                    break;
                }
                case SEM_SIGNAL: {
                    if((sem_t) par1 == nullptr){
                        __asm__ volatile ("mv a0, %0" : : "r" (-1));
                        break;
                    }

                    uint64 volatile status = ((sem_t) par1)->signal();

                    __asm__ volatile ("mv a0, %0" : : "r" (status));

                    break;
                }
                case SEM_TIMEDWAIT: {
                    volatile sem_t sem = (sem_t) par1;

                    if(sem == nullptr){
                        __asm__ volatile ("mv a0, %0" : : "r" (-3));
                        break;
                    }

                    if(par2 == 0){
                        __asm__ volatile ("mv a0, %0" : : "r" (-4));
                        break;
                    }

                    _thread::running->timeWait = par2;

                    if(sem->numOfTimedBlocked == 0)
                        TimeSemList::put(sem);
                    ++sem->numOfTimedBlocked;

                    uint64 volatile status = sem->wait();

                    --sem->numOfTimedBlocked;
                    if(sem->numOfTimedBlocked == 0)
                        TimeSemList::remove(sem);

                    __asm__ volatile ("mv a0, %0" : : "r" (status));

                    break;
                }
                case SEM_TRYWAIT: {
                    if((sem_t) par1 == nullptr){
                        __asm__ volatile ("mv a0, %0" : : "r" (-3));
                        break;
                    }
                    sem_t volatile sem = (sem_t) par1;
                    long volatile value = sem->getValue();

                    if(value <= 0)
                        __asm__ volatile ("mv a0, %0" : : "r" (0));
                    else {
                        sem->setValue(value - 1);
                        __asm__ volatile ("mv a0, %0" : : "r" (1));
                    }

                    break;
                }
                case TIME_SLEEP: {
                    if(_thread::running == nullptr){
                        __asm__ volatile ("mv a0, %0" : : "r" (-1));
                        break;
                    }

                    time_t volatile sleepTime = par1;

                    if(sleepTime != 0)
                        SleepingThreads::putThreadToSleep(sleepTime);

                    __asm__ volatile ("mv a0, %0" : : "r" (0));

                    break;
                }
                case GETC: {
                    uint64 volatile c = _console::inputBuffer->get();

                    __asm__ volatile ("mv a0, %0" : : "r" (c));

                    break;
                }
                case PUTC: {

                    _console::outputBuffer->put(par1);

                    break;
                }
            }

            break;
        }
        case SUPERVISOR_SOFTWARE_INT: { // timer
            mc_sip(SIP_SSIP);

            SleepingThreads::timeUpdate();
            TimeSemList::timeUpdate();

            ++_thread::timeSliceCounter;
            if (_thread::timeSliceCounter >= _thread::running->getTimeSlice()) {
//                _thread::timeSliceCounter = 0;
                _thread::dispatch();
            }

            break;
        }
        case SUPERVISOR_EXTERNAL_INT: { // console
            mc_sip(SIP_SEIP);

            int IRQ = plic_claim();
            while (*((char*)CONSOLE_STATUS) & CONSOLE_RX_STATUS_BIT) {
                if(_console::inputBuffer->getCount() == _console::inputBuffer->getBufferSize())
                    break;

                volatile char c = *(char*)CONSOLE_RX_DATA;
                if(c == '\r')
                    _console::inputBuffer->put('\n');
                else
                    _console::inputBuffer->put(c);
//                _console::inputBuffer->put(*((char*)CONSOLE_RX_DATA));
            }
            plic_complete(IRQ);

            break;
        }
        default: { // irregular
//            _console::outputBuffer->put('M');
            break;
        }
    }
}
