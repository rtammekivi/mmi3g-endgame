#ifndef CSWDLSTRINGVECTOR_H
#define CSWDLSTRINGVECTOR_H

#pragma interface

#include "CHBList.h"
#include "CSwdlString.h"

class CSwdlStringVector {
public:
    CSwdlStringVector(int capacity, int increment);
    CSwdlStringVector(const CSwdlStringVector &other);
    virtual ~CSwdlStringVector();
    int count() const __asm__("FUN_0860cfc8");
    CSwdlString &operator[](int i) __asm__("FUN_0860fb94");
    const CSwdlString &operator[](int i) const __asm__("FUN_0860f880");
    int indexOf(const CSwdlString &value) const __asm__("FUN_0860eac0");
    void clear() __asm__("FUN_08622adc");
    void append(const CSwdlString &value) __asm__("FUN_08616010");
    void remove(int i) __asm__("FUN_08637890");

private:
    CHBList<CSwdlString> m_items;
};

#endif
