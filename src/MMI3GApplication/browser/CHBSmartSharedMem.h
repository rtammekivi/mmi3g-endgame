#ifndef CHBSMARTSHAREDMEM_H
#define CHBSMARTSHAREDMEM_H

#pragma interface

#include "CHBSharedMemory.h"

class CHBRefCounted {
public:
    CHBRefCounted() : m_references(0) {}
    virtual ~CHBRefCounted();
    void addReference() __asm__("FUN_0807d34c");
    void release() __asm__("FUN_0807d364");

private:
    int m_references;
};

class CHBSmartSharedMem;

class CHBSmartSharedMemRef {
public:
    CHBSmartSharedMemRef(CHBSmartSharedMem *memory = 0);
    ~CHBSmartSharedMemRef();
    CHBSmartSharedMemRef &operator=(CHBSmartSharedMem *memory) __asm__("FUN_083c695c");
    CHBSmartSharedMemRef &operator=(const CHBSmartSharedMemRef &other) { return *this = other.m_memory; }
    CHBSmartSharedMem *operator->() const { return m_memory; }

private:
    CHBSmartSharedMem *m_memory;
};

class CHBSmartSharedMem : public CHBRefCounted {
public:
    CHBSmartSharedMem(const char *name, int size);
    virtual ~CHBSmartSharedMem();
    virtual const char *className();
    static CHBSmartSharedMemRef create(const char *name, int size) __asm__("FUN_083c7680");
    char *data() __asm__("FUN_083c7438");
    int size() __asm__("FUN_083c7448");
    unsigned useCount() __asm__("FUN_083c746a");

private:
    CHBSharedMemory *m_memory;
    unsigned *m_useCount;
    char *m_data;
};

#endif
