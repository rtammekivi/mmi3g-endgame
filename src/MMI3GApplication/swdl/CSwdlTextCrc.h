#ifndef CSWDLTEXTCRC_H
#define CSWDLTEXTCRC_H

#pragma interface

#include "CSwdlString.h"

class CSwdlTextCrc {
public:
    CSwdlTextCrc(int table);
    ~CSwdlTextCrc();
    void update(const CSwdlString &text) __asm__("FUN_086c4da0");
    void update(unsigned value) __asm__("FUN_086c4d28");
    void update(long long value) __asm__("FUN_086c4d6c");
    void update(unsigned char value) __asm__("FUN_086c4ca8");
    unsigned value() const { return m_value; }
    void setValue(unsigned value) { m_value = value; }
    void reset() { m_value = initialValues[m_table]; }
    static const unsigned initialValues[] __asm__("d_09a394b4");

private:
    void *m_vtable;
    int m_table;
    unsigned m_value;
};

#endif
