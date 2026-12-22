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

extern const CHBHeapSemaphoreData heapSemaphoreInit __asm__("d_093d5ec0");

class CHBHeapSemaphore {
public:
    void create(int count, int a, int max) __asm__("FUN_08080380");
    void destroy() __asm__("FUN_08080488");
    int lock(unsigned timeout) __asm__("FUN_080804bc");
    void unlock() __asm__("FUN_08080678");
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

    static CHBHeap *create() __asm__("FUN_0807e26c");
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

extern CHBHeap *hbHeap __asm__("d_09a31414");
extern CHBHeap hbHeapStorage __asm__("d_09a313b4");

inline CHBHeap *CHBHeap::instance()
{
    CHBHeap *heap = hbHeap;
    if (heap == 0)
        heap = create();
    return heap;
}

unsigned hbHeapFlags() __asm__("FUN_08081ec8");
int hbHeapPriority() __asm__("FUN_08081ea0");
unsigned hbHeapInterval() __asm__("FUN_08081e78");

void *hbMalloc(size_t size) __asm__("FUN_0807e348");
void hbFree(void *memory) __asm__("FUN_0807e3c4");
void *hbNew(size_t size) __asm__("FUN_0807e690");

#endif
