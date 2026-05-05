#include "../h/MemoryAllocator.hpp"

BlockHeader *MemoryAllocator::head = nullptr;

int MemoryAllocator::tryToJoin(BlockHeader *curr) {
    if (curr == nullptr)
        return 0;

    if (curr->next && ((char *) curr + curr->size * MEM_BLOCK_SIZE) == (char *) curr->next) {
        curr->size += curr->next->size;
        curr->next = curr->next->next;

        return 1;
    }
    return 0;
}

void MemoryAllocator::initMem() {
    static bool initialized = false;

    if (!initialized) {
        head = (BlockHeader *) HEAP_START_ADDR;

        head->next = nullptr;
        head->size = ((char *) HEAP_END_ADDR - (char *) HEAP_START_ADDR) / MEM_BLOCK_SIZE;

        initialized = true;
    }
}

void *MemoryAllocator::mem_alloc(size_t size) {
    if (size == 0)
        return nullptr;

    BlockHeader *curr = head, *prev = nullptr;

    for (; curr != nullptr; prev = curr, curr = curr->next)
        if (curr->size >= size)
            break;

    if (curr == nullptr)
        return nullptr;

    if (curr->size > size) {

        BlockHeader *newBlock = (BlockHeader *) ((char *) curr + size * MEM_BLOCK_SIZE);

        newBlock->size = curr->size - size;
        newBlock->next = curr->next;

        if (prev)
            prev->next = newBlock;
        else
            head = newBlock;

        curr->size = size;
    } else {
        if (prev)
            prev->next = curr->next;
        else
            head = curr->next;
    }

    void *retAdr = (char *) curr + sizeof(BlockHeader);

    curr->next = (BlockHeader *) retAdr;

    return retAdr;
}

int MemoryAllocator::mem_free(void *addr) {
    if (addr == nullptr)
        return -1;

    BlockHeader *blockHeader = (BlockHeader *) ((char *) addr - sizeof(BlockHeader));

    if (blockHeader->size == 0 || blockHeader->next != addr)
        return -2;

    BlockHeader *curr = head;

    if (head == nullptr || addr < head)
        curr = nullptr;
    else
        for (; curr->next != nullptr && addr > curr->next; curr = curr->next);


    if (curr) {
        blockHeader->next = curr->next;
        curr->next = blockHeader;
    } else {
        blockHeader->next = head;
        head = blockHeader;
    }

    tryToJoin(blockHeader);
    tryToJoin(curr);

    return 0;
}
