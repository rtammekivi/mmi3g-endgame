#ifndef CHBOUTPUTSTREAM_H
#define CHBOUTPUTSTREAM_H

#pragma interface

#include "CHBByteStream.h"

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual int size();
    virtual int available();
    virtual int flush();
    virtual int writeBytes(const void *data, unsigned size);
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned &value) __asm__("FUN_0805e9f6");

#endif
