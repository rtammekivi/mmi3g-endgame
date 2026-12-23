#ifndef NAVSTREAMOBJECT_H
#define NAVSTREAMOBJECT_H

#include "CNavDataBuffer.h"

#pragma interface

class CMostPayload;

class CHBByteReader {
public:
    CHBByteReader(const CMostPayload &payload);
    ~CHBByteReader();
    void read(unsigned char &value) __asm__("FUN_08df0d28");
    void read(unsigned short &value) __asm__("FUN_08df0dec");
    void readInt(int &value) __asm__("FUN_08df0e8c");
    void readCount(int &value) __asm__("FUN_08df0f34");
    void readText(int maximum, CHBString &text) __asm__("FUN_08df14e4");
    int isReadErr() const { return m_error; }

private:
    int m_0[2];
    int m_error;
};

enum { STREAM_TEXT_MAXIMUM = 1024 };

class CNavStreamObject {
public:
    virtual ~CNavStreamObject() {}
    virtual bool read(CNavDataBuffer &buffer);
    virtual bool write(CNavDataBuffer &buffer) const;
};

#endif
