#ifndef CLWTPOIPENDINGSET_H
#define CLWTPOIPENDINGSET_H

#pragma interface

#include "CLwtPoiSearchResult.h"

struct CLwtPoiPending {
    CLwtPoiPending();
    CLwtPoiPending(const CLwtPoiResultEntry &entry);
    CLwtPoiPending &operator=(const CLwtPoiPending &other) __asm__("FUN_08f2c47c");
    int operator==(const CLwtPoiPending &other) const __asm__("FUN_08f2c4c8");
    int operator<(const CLwtPoiPending &other) const __asm__("FUN_08f2c4f2");
    unsigned getHash() const __asm__("FUN_08f2c51e");

    CISLitLocation m_location;
    SLwtPosition m_position;
    int m_index;
    short m_language;
};

struct CLwtPoiPendingEntry {
    CLwtPoiPending m_value;
    int m_next;
};

class CLwtPoiPendingSet {
public:
    enum { NoEntry = -1, BucketAmount = 109 };

    CLwtPoiPendingSet(unsigned capacity, unsigned bucketAmount);
    virtual ~CLwtPoiPendingSet();

    void clear() __asm__("FUN_08f2c5c0");
    unsigned getAmount() const __asm__("FUN_08f2c734");
    const CLwtPoiPending &getValue(int index) const __asm__("FUN_08f2c7d0");
    unsigned getBucket(const CLwtPoiPending &value) const __asm__("FUN_08f2ca14");
    int find(const CLwtPoiPending &value) const __asm__("FUN_08f2ca4c");
    int add(const CLwtPoiPending &value) __asm__("FUN_08f2caa8");
    void sort() __asm__("FUN_08f2cb28");

private:
    unsigned m_capacity;
    unsigned m_bucketAmount;
    CLwtPoiPendingEntry *m_entries;
    unsigned m_amount;
    int *m_buckets;
};

#endif
