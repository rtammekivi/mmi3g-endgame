#ifndef CLWTINDEXSET_H
#define CLWTINDEXSET_H

#pragma interface

struct CLwtIndexSetEntry {
    int m_value;
    int m_next;
};

class CLwtIndexSet {
public:
    enum { NoEntry = -1 };

    CLwtIndexSet(unsigned capacity, unsigned bucketAmount);
    virtual ~CLwtIndexSet();

    void clear() __asm__("FUN_08f274c8");
    unsigned getAmount() const __asm__("FUN_08f27854");
    const int &getValue(int index) const __asm__("FUN_08f27864");
    static unsigned getHash(const int &value) __asm__("FUN_08f27b98");
    unsigned getBucket(const int &value) const __asm__("FUN_08f27ba8");
    int find(const int &value) const __asm__("FUN_08f27be0");
    int add(const int &value) __asm__("FUN_08f27c28");

private:
    unsigned m_capacity;
    unsigned m_bucketAmount;
    CLwtIndexSetEntry *m_entries;
    unsigned m_amount;
    int *m_buckets;
};

#endif
