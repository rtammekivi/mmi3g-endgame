#ifndef CASWDLCRC_H
#define CASWDLCRC_H

#pragma interface

#include "CSWString.h"

class CASWDLCrc {
public:
    void update(unsigned char value) __asm__("FUN_086c4ca8");
    void update(unsigned value) __asm__("FUN_086c4d28");
    void update(unsigned long long value) __asm__("FUN_086c4d6c");
    void update(const CSWString &text) __asm__("FUN_086c4da0");
    void update(const unsigned char *data, unsigned size) __asm__("FUN_086c4dec");

private:
    int m_0;
    int m_type;
    unsigned m_value;
};

#endif
