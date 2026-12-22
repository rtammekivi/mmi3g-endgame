#ifndef CGTMCCOORDSORTVECTOR_H
#define CGTMCCOORDSORTVECTOR_H

#pragma interface

#include "CGTmcRect.h"
#include "CTmcStorage.h"
#include "CTmcStorageIdUpdates.h"

class CTmcSharedMemory;

class CGTmcCoordSort : public CGTmcCoord {
public:
    enum EUpdateType { eNone, eOutside, eInside, eNew };

    CGTmcCoordSort();
    CGTmcCoordSort(int x, int y, int storageId);
    CGTmcCoordSort(CTmcSharedMemory *memory, unsigned storageId, int updateType);
    int operator>(const CGTmcCoordSort &other) const __asm__("FUN_08d63b9c");
    int storageId() const __asm__("FUN_08d62540");
    int updateType() const __asm__("FUN_08d63bc0");
    void setUpdateType(int updateType) __asm__("FUN_08d63bd0");

private:
    unsigned m_storageId;
    int m_updateType;
};

class CGTmcCoordSortList {
public:
    CGTmcCoordSortList(int ordered);
    int count() const { return m_count; }
    CGTmcCoordSort &at(int index) __asm__("FUN_08d627fc");
    int find(const CGTmcCoordSort &coord) const __asm__("FUN_08d62d1c");
    int insert(const CGTmcCoordSort &coord) __asm__("FUN_08d63754");
    void remove(int first, int last) __asm__("FUN_08d62d74");
    void reserve(int count) __asm__("FUN_08d62a74");

private:
    int m_count;
    int m_capacity;
    CGTmcCoordSort *m_data;
    int m_default[5];
    int m_ordered;
    int m_reserved;
};

class CGTmcStorageIdList {
public:
    CGTmcStorageIdList(int ordered);
    int count() const { return m_count; }
    CTmcStorageId &at(int index) __asm__("FUN_08d627e8");
    int find(const CTmcStorageId &id) const __asm__("FUN_08d62bcc");
    int insert(const CTmcStorageId &id) __asm__("FUN_08d635a0");
    void remove(int first, int last) __asm__("FUN_08d62dec");
    void reserve(int count) __asm__("FUN_08d62eb8");

private:
    int m_count;
    int m_capacity;
    CTmcStorageId *m_data;
    int m_default[3];
    int m_ordered;
    int m_reserved;
};

class CGTmcIntVector {
public:
    CGTmcIntVector();
    int count() const { return m_count; }
    int &at(int index) __asm__("FUN_08073230");
    const int &first() const __asm__("FUN_080d91c8");
    void removeFirst() __asm__("FUN_080d91e0");
    void append(const int &value) __asm__("FUN_0806dfe8");
    void remove(int first, int last) __asm__("FUN_08080b58");
    void reserve(int count) __asm__("FUN_0806de0c");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CGTmcFoundIds {
public:
    void append(const int &storageId) __asm__("FUN_0806bec8");
};

class CGTmcCoordSortVector {
public:
    CGTmcCoordSortVector(CTmcSharedMemory *memory);
    virtual ~CGTmcCoordSortVector();
    int insert(const int &storageId, int updateType) __asm__("FUN_08d637c8");
    int remove(const int &storageId) __asm__("FUN_08d63294");
    int getInsideRectangle(const CGTmcRect &rect, CGTmcFoundIds &storageIds, int updateType) __asm__("FUN_08d63024");
    int getOutsideRectangle(const CGTmcRect &rect, CGTmcFoundIds &storageIds) __asm__("FUN_08d63184");
    int resetUpdateTypes(CTmcStorageIdUpdates &updates) __asm__("FUN_08d62834");
    void traceRange(int first, int last) __asm__("FUN_08d628d4");

private:
    void traceCoord(const CGTmcCoordSort &coord) const __asm__("FUN_08d62550");
    CTmcSource *source() const { return (CTmcSource *)m_memory; }

    CGTmcCoordSortList m_coords;
    CGTmcStorageIdList m_storageIds;
    CGTmcIntVector m_xCoords;
    CGTmcIntVector m_free;
    CTmcSharedMemory *m_memory;
};

#endif
