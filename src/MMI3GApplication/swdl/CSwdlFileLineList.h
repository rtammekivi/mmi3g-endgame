#ifndef CSWDLFILELINELIST_H
#define CSWDLFILELINELIST_H

#include "CSwdlTypes.h"

class CSwdlFileLineList {
public:
    CSwdlFileLineList(int, int);
    ~CSwdlFileLineList();
    void clear() __asm__("FUN_08622adc");
    void append(const CSwdlString &line) __asm__("FUN_08616010");
    int indexOf(const CSwdlString &line) const __asm__("FUN_0860eac0");
    int count() const __asm__("FUN_0860cfc8");
    const CSwdlString &operator[](int i) const __asm__("FUN_0860f880");
    CSwdlString &at(int i) __asm__("FUN_0860fb94");

private:
    int m_0[7];
};

#endif
