#ifndef CHBBYTESTREAM_H
#define CHBBYTESTREAM_H

#pragma interface

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual int size();
    virtual int available();
    virtual int peekBytes(void *data, int size);
    virtual int readBytes(void *data, int size);
};

CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_0805e9d8");

struct CHBByteBlock {
    volatile unsigned count;
    unsigned size;
    char *data;
};

class CHBByteStream {
public:
    CHBByteStream(unsigned size);
    ~CHBByteStream();
    CHBByteStream &operator=(const CHBByteStream &other) __asm__("FUN_08c7a8f0");
    void release() __asm__("FUN_08c7a7fc");
    void resize(unsigned size, int force) __asm__("FUN_08c7aa78");
    void reserve(unsigned size, int force) __asm__("FUN_08c7aae4");
    int write(const char *data, int size, int position) __asm__("FUN_08c7ab14");

    CHBByteBlock *m_block;
};

CHBInputStream &operator>>(CHBInputStream &stream, CHBByteStream &bytes) __asm__("FUN_08c7a984");

#endif
