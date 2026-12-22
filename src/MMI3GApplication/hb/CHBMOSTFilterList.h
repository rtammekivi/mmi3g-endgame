#ifndef CHBMOSTFILTERLIST_H
#define CHBMOSTFILTERLIST_H

#pragma interface

struct CHBMOSTFilter {
    CHBMOSTFilter(const unsigned short &fblockKey, const unsigned short &functionId);

    unsigned short m_fblockKey;
    unsigned short m_functionId;
};

struct CHBMOSTFilterOrder {
    int compare(const CHBMOSTFilter &a, const CHBMOSTFilter &b) const __asm__("FUN_0808b2c0");
};

int hbUpperBound(const CHBMOSTFilter *filters, int count, const CHBMOSTFilter &filter, const CHBMOSTFilterOrder &order)
    __asm__("FUN_0808b2e0");
int hbLowerBound(const CHBMOSTFilter *filters, int count, const CHBMOSTFilter &filter, const CHBMOSTFilterOrder &order)
    __asm__("FUN_0808b3ec");

class CHBMOSTFilterList {
public:
    int count() const { return m_count; }
    CHBMOSTFilter &at(int index) __asm__("FUN_0808b278");
    int upperBound(const unsigned short &fblockKey) __asm__("FUN_0808b3a8");
    int lowerBound(const unsigned short &fblockKey) __asm__("FUN_0808b4b4");
    void insert(const unsigned short &fblockKey, const unsigned short &functionId) __asm__("FUN_0808bdf4");
    void remove(int first, int last) __asm__("FUN_0808bfd4");

private:
    int m_count;
};

#endif
