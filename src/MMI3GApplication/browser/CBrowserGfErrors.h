#ifndef CBROWSERGFERRORS_H
#define CBROWSERGFERRORS_H

#pragma interface

#include "CHBString.h"

class CBrowserGfErrors {
public:
    CBrowserGfErrors() __asm__("FUN_083c7200");
    void reset() __asm__("FUN_083c7230");
    const CHBString &text() const __asm__("FUN_083c724c");
    CHBString names(const int calls) const __asm__("FUN_083c725c");
    void add(int calls, int error) __asm__("FUN_083c7330");

    static const int setPenWidth __asm__("d_094f4dbc");
    static const int drawPolyFill __asm__("d_094f4dc0");
    static const int drawPolyline __asm__("d_094f4dc4");
    static const int drawRect __asm__("d_094f4dc8");
    static const int setClipping __asm__("d_094f4dcc");

private:
    CHBString m_text;
};

#endif
