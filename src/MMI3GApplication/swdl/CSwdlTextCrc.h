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
    unsigned value() const { return m_value; }

private:
    void *m_vtable;
    int m_table;
    unsigned m_value;
};

#endif
