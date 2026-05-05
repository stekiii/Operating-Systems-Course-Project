#ifndef _memoryallocator
#define _memoryallocator

#include "../lib/hw.h"

struct BlockHeader {
    size_t size; // size in MEM_BLOCKs, incuding header
    BlockHeader *next;
};

class MemoryAllocator {
private:
    static BlockHeader *head;

    static int tryToJoin(BlockHeader* cur);

    MemoryAllocator() {}
    MemoryAllocator& operator=(const MemoryAllocator&) = delete;
    ~MemoryAllocator() {}
public:
    static void initMem();
    static void *mem_alloc(size_t size); // size in MEM_BLOCKs, incuding header
    static int mem_free(void *);
};

#endif
