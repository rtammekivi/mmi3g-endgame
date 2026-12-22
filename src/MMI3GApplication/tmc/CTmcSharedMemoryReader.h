#ifndef CTMCSHAREDMEMORYREADER_H
#define CTMCSHAREDMEMORYREADER_H

#pragma interface

#include "CHBString.h"

class CTmcStorageIdUpdates;

class CTmcSharedMemoryReader {
public:
    static void *operator new(unsigned size) throw();
    CTmcSharedMemoryReader();
    virtual void erased(int storageId, const CHBString &path) __asm__("FUN_080f8c2c");
    virtual void inserted(int storageId, const CHBString &path) __asm__("FUN_080f8c9c");
    int initialize(void *address, unsigned length) __asm__("FUN_080fb608");
    int version(int &major, int &minor) const __asm__("FUN_080fb64a");
    int messageId(int storageId) const __asm__("FUN_080fafd8");

private:
    int m_4[5];
};

class CTmcMessageMemory : public CTmcSharedMemoryReader {
public:
    CTmcMessageMemory();
    void collect(CTmcStorageIdUpdates &updates) __asm__("FUN_080f8320");
};

#endif
