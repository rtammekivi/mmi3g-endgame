#ifndef CHBLOGDEVREGISTRY_H
#define CHBLOGDEVREGISTRY_H

#pragma interface

#include "CHBLogFuncBase.h"

struct CHBLogDevKindEntry {
    CHBLogDevKindEntry(const unsigned char &fblockId, CHBLogDevBase *const &device);
    ~CHBLogDevKindEntry();

    unsigned char m_fblockId;
    CHBLogDevBase *m_device;
};

struct CHBLogDevKindOrder {
    int compare(const CHBLogDevKindEntry &a, const CHBLogDevKindEntry &b) const __asm__("FUN_0808dc30");
};

class CHBLogDevKindMap {
public:
    ~CHBLogDevKindMap();
    int count() const { return m_count; }
    const CHBLogDevKindEntry &at(int index) const __asm__("FUN_08065fe8");
    int insert(const CHBLogDevKindEntry &entry) __asm__("FUN_0808e1f0");

    int m_count;
    int m_4[6];
};

int hbLowerBound(const CHBLogDevKindEntry &entry, const CHBLogDevKindMap &map, const CHBLogDevKindOrder &order)
    __asm__("FUN_0808dd04");
int hbFindFirst(const CHBLogDevKindEntry &entry, const CHBLogDevKindMap &map) __asm__("FUN_0808dd80");

struct CHBLogDevAddressEntry {
    unsigned short m_address;
    CHBLogDevBase *m_device;
};

class CHBLogDevAddressMap {
public:
    ~CHBLogDevAddressMap();
    int count() const { return m_count; }
    int find(const unsigned short &address) const __asm__("FUN_0808e6b0");
    const CHBLogDevAddressEntry &at(int index) const __asm__("FUN_0808db44");

    int m_count;
    int m_4[6];
};

class CHBLogDevPendingMap {
public:
    ~CHBLogDevPendingMap();
    int count() const { return m_count; }
    const CHBLogDevAddressEntry &at(int index) const __asm__("FUN_08065c08");

    int m_count;
    int m_4[6];
};

class CHBLogDevRegistry {
public:
    ~CHBLogDevRegistry();
    CHBLogDevBase *find(unsigned char fblockId, void *context) __asm__("FUN_0808dd9c");
    void add(unsigned char fblockId, CHBLogDevBase *device, void *context) __asm__("FUN_0808e264");
    CHBLogDevBase *find(unsigned short address) const __asm__("FUN_0808e6f4");

    CHBLogDevAddressMap m_addresses;
    CHBLogDevPendingMap m_pending;
    CHBLogDevKindMap m_kinds;
    CHBLogDevPendingMap m_84;
};

#endif
