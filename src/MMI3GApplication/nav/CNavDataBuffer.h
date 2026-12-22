#ifndef CNAVDATABUFFER_H
#define CNAVDATABUFFER_H

#include "CHBString.h"

class CMostPayload;

#pragma interface

extern int navTextEncoding __asm__("d_09a328e4");

class CNavText : public CHBString {
public:
    CNavText(const char *text, int encoding = navTextEncoding, int isRaw = 0);
    CNavText(const unsigned char *text, int encoding = navTextEncoding, int isRaw = 0);
    ~CNavText();

private:
    int m_encoding;
};

class CNavPayloadSource {
public:
    virtual ~CNavPayloadSource();
};

class CNavPayloadSink {
public:
    virtual ~CNavPayloadSink();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const void *data, unsigned size);
};

class CNavPayload : public CNavPayloadSource, public CNavPayloadSink {
public:
    CNavPayload(int capacity);
    CNavPayload(const CNavPayload &other);
    ~CNavPayload();
    int size() const { return m_size; }
    unsigned remaining() const
    {
        return (unsigned)m_size > (unsigned)m_position ? (unsigned)m_size - (unsigned)m_position : 0;
    }
    const char *data() const __asm__("FUN_0807d964");
    void reserve(int size) __asm__("FUN_0807db4c");
    void clear() __asm__("FUN_0807a1cc");
    int append(const void *data, unsigned size)
    {
        CNavPayloadSink &sink = *this;
        return sink.write(data, size);
    }

private:
    int m_8[2];
    int m_size;
    int m_position;
};

class CNavDataBuffer : public CNavPayload {
public:
    CNavDataBuffer(int capacity);
    CNavDataBuffer(const CNavDataBuffer &other);
    ~CNavDataBuffer();
    int read(void *data, unsigned size, int *length, int offset) __asm__("FUN_08df006c");
    int store(const void *data, int size) __asm__("FUN_08deff34");
    int assign(const void *data, int size) __asm__("FUN_08deff80");
    void reset(int position) __asm__("FUN_08df0938");
    void writeByte(unsigned char value) __asm__("FUN_08df01a0");
    void writeShort(unsigned short value) __asm__("FUN_08df04ac");
    void writeInt(int value) __asm__("FUN_08df0500");
    void writeMode(int mode) __asm__("FUN_08df0498");
    int assignPayload(const CMostPayload &payload) __asm__("FUN_08deff94");
    void writeSelection(int mode) __asm__("FUN_08df0478");
    int isOk() const __asm__("FUN_08df0438");
    void writeLong(int high, int low)
    {
        writeInt(high);
        writeInt(low);
    }
    void writeCount(int count) __asm__("FUN_08df0550");
    void writeText(const CHBString &text) __asm__("FUN_08df07ac");
    void clear() __asm__("FUN_081ede1c");
    int writeData(const void *data, int size) __asm__("FUN_08df0032");
    void rewind() __asm__("FUN_08df0924");
    void readByte(unsigned char *value) __asm__("FUN_08df0278");
    void readShort(unsigned short *value) __asm__("FUN_08df02ec");
    void readInt(int *value) __asm__("FUN_08df037c");
    void readCount(int *count) __asm__("FUN_08df0424");
    void setEncoding(int encoding) { m_encoding = encoding; }
    int length() const __asm__("FUN_081b0284");

private:
    int m_24[2];
    int m_encoding;
};

class CNavDataObject {
public:
    virtual ~CNavDataObject();
    virtual void v2();
    virtual int read(CNavDataBuffer &buffer);
    virtual int write(CNavDataBuffer &buffer) const;
    int size() const __asm__("FUN_08e3edd4");
};

class CNavLocationObject {
public:
    virtual ~CNavLocationObject();
    virtual void v2();
    virtual int write(CNavDataBuffer &buffer) const;
    int statFlag() const { return m_statFlag; }

private:
    int m_4;
    int m_statFlag;
};

#endif
