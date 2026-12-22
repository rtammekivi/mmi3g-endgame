#ifndef CHEAPMEMORYHEAP_H
#define CHEAPMEMORYHEAP_H

#pragma interface

class CHeapManagement;
class CHeapObject;

class CHeapMemoryHeap {
public:
    CHeapMemoryHeap(unsigned size, CHeapMemoryHeap *next);
    CHeapMemoryHeap(void *memory, unsigned size, CHeapMemoryHeap *next, int initialize);
    ~CHeapMemoryHeap();
    bool startRecovery(int offset) __asm__("FUN_080b9588");
    bool finishRecovery() __asm__("FUN_080b9940");
    int find(unsigned size, int time, CHeapObject **best, int *bestTime, int *bestInUse)
        __asm__("FUN_080b9a40");
    CHeapObject *allocate(unsigned size, CHeapObject *object, CHeapManagement *management) __asm__("FUN_080b9da8");
    void dump() __asm__("FUN_080ba098");
    void getAllocatedMemorySize(int amount, const int *times, unsigned *sizes, int *counts) __asm__("FUN_080ba1f4");
    void getFreeMemorySize(int *counts, unsigned *sizes) __asm__("FUN_080ba2c4");
    int hasMemory() const { return m_memory != 0; }

    char *m_memory;
    unsigned m_size;
    int m_isOwner;
    CHeapMemoryHeap *m_next;
    CHeapObject *m_first;
};

#endif
