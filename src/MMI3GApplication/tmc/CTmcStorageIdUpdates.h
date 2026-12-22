#ifndef CTMCSTORAGEIDUPDATES_H
#define CTMCSTORAGEIDUPDATES_H

#pragma interface

class CHBString;
class CTmcSharedMemory;

class CTmcStorageIdUpdate {
public:
    enum { INSERT, REMOVE, UPDATE };

    int type() const __asm__("FUN_080f8418");
    int count() const __asm__("FUN_080f8428");
    int storageId(int index) const __asm__("FUN_080f8598");
};

class CTmcStorageIdUpdates {
public:
    CTmcStorageIdUpdates();
    ~CTmcStorageIdUpdates();
    int count() const __asm__("FUN_080f8448");
    CTmcStorageIdUpdate &operator[](int index) __asm__("FUN_080f8538");
    void updateUsecounts(CTmcSharedMemory *memory, int insert, const CHBString &path) __asm__("FUN_080f85c0");

private:
    int m_data[8];
};

#endif
