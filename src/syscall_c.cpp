#include "../h/syscall_c.hpp"
#include "../h/MemoryAllocator.hpp"

inline uint64 sys_call(uint64 systemCallCode, uint64 par1, uint64 par2, uint64 par3, uint64 par4) {
    __asm__ volatile ("mv a4, %0" : : "r" (par4));
    __asm__ volatile ("mv a3, %0" : : "r" (par3));
    __asm__ volatile ("mv a2, %0" : : "r" (par2));
    __asm__ volatile ("mv a1, %0" : : "r" (par1));
    __asm__ volatile ("mv a0, %0" : : "r" (systemCallCode));
    __asm__ volatile ("ecall");

    uint64 volatile result;
    __asm__ volatile ("mv %0, a0" : "=r" (result));
    return result;
}

void *mem_alloc(size_t size) {
    size_t numOfBlocks = (size + sizeof(BlockHeader) + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;

    return (void *) sys_call(MEM_ALLOC, numOfBlocks);
}

int mem_free(void *addr) {
    return sys_call(MEM_FREE, (uint64) addr);
}

int thread_create(thread_t *handle, void (*start_routine)(void *), void *arg) {
    uint64* stack = start_routine ? new uint64[DEFAULT_STACK_SIZE] : 0;

    return sys_call(THREAD_CREATE, (uint64) handle, (uint64) start_routine, (uint64) arg, (uint64) stack);
}

int thread_exit() {
    return sys_call(THREAD_EXIT);
}

void thread_dispatch() {
    sys_call(THREAD_DISPATCH);
}

int sem_open(sem_t *handle, unsigned int init) {
    return sys_call(SEM_OPEN, (uint64) handle, init);
}

int sem_close(sem_t handle) {
    return sys_call(SEM_CLOSE, (uint64) handle);
}

int sem_wait(sem_t id) {
    return sys_call(SEM_WAIT, (uint64) id);
}

int sem_signal(sem_t id) {
    return sys_call(SEM_SIGNAL, (uint64) id);
}

int sem_timedwait(sem_t id, time_t timeout) {
    return sys_call(SEM_TIMEDWAIT, (uint64) id, timeout);
}

int sem_trywait(sem_t id) {
    return sys_call(SEM_TRYWAIT, (uint64) id);
}


int time_sleep(time_t timeout) {
    return sys_call(TIME_SLEEP, timeout);
}


char getc() {
    return sys_call(GETC);
}

void putc(char c) {
    sys_call(PUTC, c);
}

