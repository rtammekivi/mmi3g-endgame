#ifndef CTMCSTORAGEIDUPDATES_H
#define CTMCSTORAGEIDUPDATES_H

#pragma interface

#include "tmcEvents.h"

class CTmcSharedMemory;

class CTmcStorageIdUpdate {
public:
    enum { INSERT, REMOVE, UPDATE, UNKNOWN };

    CTmcStorageIdUpdate();
    CTmcStorageIdUpdate(int type, int storageId, int newStorageId);
    void setType(int type) __asm__("FUN_080f8438");
    void append(int storageId) __asm__("FUN_080f8860");
    int type() const __asm__("FUN_080f8418");
    int count() const __asm__("FUN_080f8428");
    int storageId(int index) const __asm__("FUN_080f8598");

private:
    int m_type;
    CTmcIdList m_storageIds;
};

class CTmcStorageIdUpdates {
public:
    CTmcStorageIdUpdates();
    ~CTmcStorageIdUpdates();
    int count() const __asm__("FUN_080f8448");
    CTmcStorageIdUpdate &operator[](int index) __asm__("FUN_080f8538");
    void append(const CTmcStorageIdUpdate &update) __asm__("FUN_080f8bd0");
    void updateUsecounts(CTmcSharedMemory *memory, int insert, const CHBString &path) __asm__("FUN_080f85c0");

private:
    int m_data[8];
};

#endif
