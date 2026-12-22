#ifndef CNAVDATABUFFER_H
#define CNAVDATABUFFER_H

#include "CHBString.h"

#pragma interface

extern int navTextEncoding __asm__("d_09a328e4");

class CNavText : public CHBString {
public:
    CNavText(const char *text, int encoding = navTextEncoding, int isRaw = 0);
    ~CNavText();

private:
    int m_encoding;
};

class CNavDataBuffer {
public:
    CNavDataBuffer(int capacity);
    ~CNavDataBuffer();
    int read(void *data, unsigned size, int *length, int offset) __asm__("FUN_08df006c");
    void reset(int position) __asm__("FUN_08df0938");
    void writeByte(unsigned char value) __asm__("FUN_08df01a0");
    void writeShort(unsigned short value) __asm__("FUN_08df04ac");
    void writeInt(int value) __asm__("FUN_08df0500");
    void writeLong(int high, int low)
    {
        writeInt(high);
        writeInt(low);
    }
    void writeCount(int count) __asm__("FUN_08df0550");
    void writeText(const CHBString &text) __asm__("FUN_08df07ac");
    int length() const __asm__("FUN_081b0284");

private:
    int m_0[9];
};

class CNavDataObject {
public:
    virtual ~CNavDataObject();
    virtual void v2();
    virtual int read(CNavDataBuffer &buffer);
    virtual int write(CNavDataBuffer &buffer) const;
    int size() const __asm__("FUN_08e3edd4");
};

#endif
