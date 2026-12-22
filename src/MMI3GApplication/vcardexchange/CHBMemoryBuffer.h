#ifndef CHBMEMORYBUFFER_H
#define CHBMEMORYBUFFER_H

#include "../addressbook/CAddressbookEntry.h"

#pragma interface

class CHBMemoryBuffer : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryBuffer();
    virtual ~CHBMemoryBuffer();
    const char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_size; }
    unsigned available() const { return m_size > m_position ? m_size - m_position : 0; }
    int get(unsigned char &character) __asm__("FUN_0805e960");

private:
    int m_8[2];
    unsigned m_size;
    unsigned m_position;
};

#endif
