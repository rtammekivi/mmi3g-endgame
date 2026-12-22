#ifndef CLOCATION_H
#define CLOCATION_H

#pragma interface
#include "CHBString.h"

class CNavPosition;

class CLocation {
public:
    CLocation();
    ~CLocation();
    CLocation &operator=(const CLocation &other) __asm__("FUN_0834498c");
    int set(int field, const CHBString &value) __asm__("FUN_08344208");
    int has(int field) const __asm__("FUN_0834351c");
    void remove(int field) __asm__("FUN_08344734");
    int position(int field, CNavPosition &position) const __asm__("FUN_0834393c");
    CHBString toString() const __asm__("FUN_083431e0");

private:
    int m_0[8];
};

#endif
