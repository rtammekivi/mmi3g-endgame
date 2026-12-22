#ifndef CHEAPOBJECTBASEPOINTER_H
#define CHEAPOBJECTBASEPOINTER_H

#pragma interface

class CHeapJobBase;
class CHeapJobQueue;
class CHeapManagement;
class CHeapObject;
class CHeapObjectBasePointer;

class CHeapObjectLoader {
public:
    virtual int load(CHeapObjectBasePointer *pointer, void *context) = 0;
    virtual CHeapManagement *getManagement() = 0;
};

class CHeapObjectBasePointer {
public:
    CHeapObjectBasePointer();
    ~CHeapObjectBasePointer();

    void checkPointer(CHeapObject *object) __asm__("FUN_080b8c00");
    void checkPointerOr(CHeapObject *object, CHeapObject *other) __asm__("FUN_080b8c60");
    void lock() __asm__("FUN_080b8ccc");
    void unlock() __asm__("FUN_080b8cdc");
    CHeapObject *getAndAdd() __asm__("FUN_080b8cec");
    CHeapObject *getAndAdd(CHeapObjectLoader *loader, CHeapJobQueue *queue, void *context) __asm__("FUN_080b921c");
    void set(CHeapObject *object) __asm__("FUN_080b8d88");
    void assign(CHeapObject *object) __asm__("FUN_080b8dbc");
    void reset() __asm__("FUN_080b8e10");
    void destroy() __asm__("FUN_080b8e50");
    bool recover(int offset) __asm__("FUN_080b8eb4");
    bool startLoading(CHeapJobBase *job, CHeapJobQueue *queue, CHeapObject *object) __asm__("FUN_080b8f90");
    static void onLoaded(CHeapJobBase *const job) __asm__("FUN_080b904c");
    int waitForLoading(CHeapJobQueue *queue) __asm__("FUN_080b91d4");
    int isLoading() const { return m_loadJobId != 0; }
    CHeapObject *getObject() const { return m_object; }

    CHeapObject *m_object;
    unsigned short m_loadJobId;
};

#endif
