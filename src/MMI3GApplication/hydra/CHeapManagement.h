#ifndef CHEAPMANAGEMENT_H
#define CHEAPMANAGEMENT_H

#pragma interface

#include "CHeapJobQueue.h"

class CHeapManagement;
class CHeapMemoryHeap;
class CHeapObject;

class CHeapMonitor {
public:
    virtual void begin(CHeapManagement *management) = 0;
    virtual void end(CHeapManagement *management) = 0;
    virtual void report(CHeapManagement *management, unsigned size, int value) = 0;
};

class CHeapObserver {
public:
    virtual void onRemove(CHeapObject *object) = 0;
};

class CHeapManagement : public CHeapJobQueue {
public:
    enum { MaximumObserverAmount = 5 };

    CHeapManagement(unsigned heapSize, unsigned short initialJobId, int allocateNewHeaps);
    CHeapManagement(void *memory, unsigned size, unsigned short initialJobId, int initialize);
    ~CHeapManagement();
    int hasMemory() const __asm__("FUN_080b75b4");
    bool startRecovery(int offset) __asm__("FUN_080b77ac");
    bool finishRecovery() __asm__("FUN_080b77e4");
    void requestMemory() __asm__("FUN_080b7814");
    CHeapObject *allocate(unsigned size, int grow) __asm__("FUN_080b7830");
    static void start() __asm__("FUN_080b79c0");
    static bool stop(int *status) __asm__("FUN_080b7a00");
    void dump() __asm__("FUN_080b7ab0");
    void getAllocatedMemorySize(int amount, const int *times, unsigned *sizes, int *counts) __asm__("FUN_080b7ad4");
    void getFreeMemorySize(int *counts, unsigned *sizes) __asm__("FUN_080b7b70");
    void onRemove(CHeapObject *object) __asm__("FUN_080b7bf4");
    void addReferencedMemory(unsigned size) __asm__("FUN_080b7c5c");
    void removeReferencedMemory(unsigned size) __asm__("FUN_080b7c98");
    void begin() __asm__("FUN_080b7ce0");
    void end() __asm__("FUN_080b7cfc");
    void report(int value) __asm__("FUN_080b7d18");

    CHeapMemoryHeap *m_heaps;
    unsigned m_growSize;
    int m_order;
    CHeapObserver *m_observers[MaximumObserverAmount];
    int m_observerAmount;
    unsigned m_referencedMemory;
    CHeapMonitor *m_monitor;
    int m_isAvailable;
    int m_160;
};

#endif
