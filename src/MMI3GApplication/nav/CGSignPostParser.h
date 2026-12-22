#ifndef CGSIGNPOSTPARSER_H
#define CGSIGNPOSTPARSER_H

#pragma interface

#include "CGSignPostItem.h"

template <> CGSignPostItem &CHBList<CGSignPostItem>::operator[](int i) __asm__("FUN_08336edc");

class CGSignPostParser {
public:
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
