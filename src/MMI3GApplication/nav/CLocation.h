#ifndef CLOCATION_H
#define CLOCATION_H

#pragma interface
#include "CHBString.h"

class CLocation {
public:
    CLocation();
    ~CLocation();
    CLocation &operator=(const CLocation &other) __asm__("FUN_0834498c");
    int set(int field, const CHBString &value) __asm__("FUN_08344208");
    CHBString toString() const __asm__("FUN_083431e0");

private:
    int m_0[8];
};

#endif
