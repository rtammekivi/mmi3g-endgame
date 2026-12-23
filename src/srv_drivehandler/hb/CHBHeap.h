#ifndef CHBHEAP_H
#define CHBHEAP_H

#pragma interface

typedef __SIZE_TYPE__ size_t;

struct CHBHeapBlock {
    CHBHeapBlock *m_previous;
    CHBHeapBlock *m_next;
    int m_size;
    int m_startTag;
};

struct CHBHeapSemaphoreData {
    int m_0[8];
};

extern const CHBHeapSemaphoreData heapSemaphoreInit __asm__("d_080775d0");

class CHBHeapSemaphore {
public:
    void create(int count, int a, int max) __asm__("FUN_08056d08");
    void destroy() __asm__("FUN_08056e10");
    int lock(unsigned timeout) __asm__("FUN_08056e44");
    void unlock() __asm__("FUN_08057000");
    void reset() { m_data = heapSemaphoreInit; }

    CHBHeapSemaphoreData m_data;
};

struct CHBHeapSize {
    CHBHeapSize(int size) : m_size(size) {}
    CHBHeapSize(const CHBHeapSize &other);

    int m_size;
};

struct CHBHeap {
    typedef void *(*AllocateHook)(void *memory, int size, CHBHeap *heap);
    typedef void *(*FreeHook)(void *memory, CHBHeap *heap);

    static CHBHeap *create() __asm__("FUN_08054c38");
    static CHBHeap *instance();

    unsigned m_flags;
    int m_used;
    int m_headerSize;
    int m_overhead;
    AllocateHook m_allocateHook;
    FreeHook m_freeHook;
    int m_startTag;
    int m_endTag;
    int m_fill;
    int m_fillValue;
    int m_mutex[2];
    CHBHeapBlock *m_first;
    CHBHeapBlock *m_last;
    int m_thread;
    int m_running;
    CHBHeapSemaphore m_semaphore;
};

extern CHBHeap *hbHeap __asm__("d_0807f68c");
extern CHBHeap hbHeapStorage __asm__("d_0807f62c");

inline CHBHeap *CHBHeap::instance()
{
    CHBHeap *heap = hbHeap;
    if (heap == 0)
        heap = create();
    return heap;
}

unsigned hbHeapFlags() __asm__("FUN_08058700");
int hbHeapPriority() __asm__("FUN_080586d8");
unsigned hbHeapInterval() __asm__("FUN_080586b0");

void *hbMalloc(size_t size) __asm__("FUN_08054d14");
void hbFree(void *memory) __asm__("FUN_08054d7c");
void *hbNew(size_t size) __asm__("FUN_08054ff8");

#endif
