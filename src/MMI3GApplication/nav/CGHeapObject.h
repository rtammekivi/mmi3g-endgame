#ifndef CGHEAPOBJECT_H
#define CGHEAPOBJECT_H

#pragma interface

#include "CGHydraScope.h"

class CGHeapHandle;
class CGHeapRequest;

int gdbHeapTime() __asm__("FUN_080b6a08");

class CGHeapObject {
public:
    CGHeapObject();
    CGHeapObject(int kind, CGHeapHandle *handle);
    virtual ~CGHeapObject();
    virtual int isReleasable();
    virtual int lastAccess();
    virtual void object4();
    virtual void object5(CGHeapObject *next);
    virtual void object6();
    virtual void object7(CGHeapRequest *request);
    virtual void object8();
    virtual void object9();
    virtual void object10();
    static void *operator new(unsigned size, int owner, int flags) throw() __asm__("FUN_080b7314");
    static void operator delete(void *object) __asm__("FUN_080b6afc");
    void unlock() __asm__("FUN_080b6ffc");
    void setLoaded() __asm__("FUN_080b6ef0");
    void shrink(unsigned size, int owner) __asm__("FUN_080b744c");
    void moveTo(CGHeapHandle &handle) __asm__("FUN_080b7354");
    void touch() { m_4[0] = gdbHeapTime(); }
    char *end() { return reinterpret_cast<char *>(this) + m_objectSize; }

private:
    int m_4[3];
    int m_objectSize;
    int m_20[2];
};

class CGHeapListener {
public:
    virtual void released();
};

class CGHeapReference;

class CGHeapSource {
public:
    int owner() const { return m_owner; }
    int loadContainer(unsigned long long key, CGHeapReference &container, int priority) __asm__("FUN_08ce0a78");
    int load(int a, int b, long long key) __asm__("FUN_08ce09f0");

private:
    int m_0[7];
    int m_owner;
};

class CGHeapHandle;

class CGHeapReference {
public:
    CGHeapReference() : m_object(0) {}
    CGHeapReference(CGHeapObject *object) : m_object(0) { set(object); }
    explicit CGHeapReference(const CGHeapObject *object);
    CGHeapReference(const CGHeapReference &other);
    CGHeapReference(CGHeapHandle &handle);
    CGHeapReference(CGHeapHandle &handle, CGHeapListener *listener, int owner, int index);
    ~CGHeapReference();
    int assign(const CGHeapReference &other) __asm__("FUN_08cc4914");
    void set(CGHeapObject *object) __asm__("FUN_08cc4974");
    CGHeapSource *get() const { return m_object; }
    int isUsed() const { return m_object != 0; }

private:
    CGHeapSource *m_object;
};

class CGHeapHandle {
public:
    CGHeapHandle();
    ~CGHeapHandle();
    void clear() __asm__("FUN_080b8e50");
    void release() __asm__("FUN_080b8e10");
    int startRequest(CGHeapRequest *request, int owner, CGHeapObject *object) __asm__("FUN_080b8f90");
    int waitForRequest(int owner) __asm__("FUN_080b91d4");
    void finishRequest() __asm__("FUN_080b8ccc");
    void lock() __asm__("FUN_080b8ccc");
    void unlock() __asm__("FUN_080b8cdc");
    void assign(CGHeapObject *object) __asm__("FUN_080b8dbc");
    CGHeapObject *object() const { return m_object; }
    int isPending() const { return m_token != 0; }

private:
    CGHeapObject *m_object;
    unsigned short m_token;
};

class CGHeapMutex {
public:
    void lock() __asm__("FUN_080b675c");
    void unlock() __asm__("FUN_080b68b8");
};

class CGHeapLock {
public:
    CGHeapLock(CGHeapMutex *mutex);
    ~CGHeapLock();

    void lock(CGHeapMutex *mutex)
    {
        m_mutex = mutex;
        if (mutex)
            mutex->lock();
        m_depth++;
    }

    void unlock()
    {
        m_depth--;
        if (m_mutex)
            m_mutex->unlock();
    }

private:
    CGHeapMutex *m_mutex;
    int m_depth;
};

#endif
