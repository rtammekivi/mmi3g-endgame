#ifndef CNAVDATABUFFER_H
#define CNAVDATABUFFER_H

#pragma interface

class CNavDataBuffer {
public:
    CNavDataBuffer(int capacity);
    ~CNavDataBuffer();
    int read(void *data, unsigned size, int *length, int offset) __asm__("FUN_08df006c");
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
