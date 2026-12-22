#ifndef CGSIGNPOSTPARSER_H
#define CGSIGNPOSTPARSER_H

#pragma interface

#include "CGSignPostItem.h"

template <> void CHBList<CGSignPostItem>::append(const CGSignPostItem &item) __asm__("FUN_08338510");
template <> CGSignPostItem &CHBList<CGSignPostItem>::operator[](int i) __asm__("FUN_08336edc");

struct CGSignPostPair {
    CHBString toString() const __asm__("FUN_08340d10");

    int m_type;
    CHBString m_text;
};

class CGSignPostPairList {
public:
    int count() const __asm__("FUN_08340e40");
    const CGSignPostPair &operator[](int index) const __asm__("FUN_08341240");
};

class CGSignPostParser {
public:
    void clear() __asm__("FUN_0833836c");
    void parse(const CGSignPostPairList &pairs) __asm__("FUN_0833852c");
    const CHBString &country() const __asm__("FUN_08336bf4");
    const CHBString &state() const __asm__("FUN_08336c06");
    int itemCount() const __asm__("FUN_08336c18");
    const CGSignPostItem &item(int index) const __asm__("FUN_08336ec4");
    void dump() __asm__("FUN_08337d54");

private:
    int m_0;
    CHBList<CGSignPostItem> m_items;
    CHBString m_country;
    CHBString m_state;
};

#endif
