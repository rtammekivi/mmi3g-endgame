#ifndef CHBTRACESTREAM_H
#define CHBTRACESTREAM_H

class CHBStreamBase {
public:
    CHBStreamBase();
    virtual ~CHBStreamBase();
};

class CHBStreamBuffer {
public:
    virtual ~CHBStreamBuffer();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int write(const void *data, unsigned size);
    void writeData(const void *data, unsigned size) { write(data, size); }

    int m_4;
    int m_8;
    int m_size;
    int m_16;
};

class CHBTraceStream : public CHBStreamBase, public CHBStreamBuffer {
public:
    CHBTraceStream();
    ~CHBTraceStream();
    void writeByte(unsigned char value) __asm__("FUN_0807a008");
    void writeShort(unsigned short value) __asm__("FUN_0807a028");
    void clear() __asm__("FUN_0807a1cc");
    void writeLong(int value) __asm__("FUN_0807a06c");
    void writeString(const char *text, unsigned size, unsigned width) __asm__("FUN_0807a0d4");
};

class CHBTraceMessage {
public:
    CHBTraceMessage(int type, int arg, unsigned length);
    ~CHBTraceMessage();

    unsigned char m_header[4];
    CHBTraceStream m_stream;
    int m_28;
};

unsigned hbTraceTime() __asm__("FUN_0807a20c");

#endif
