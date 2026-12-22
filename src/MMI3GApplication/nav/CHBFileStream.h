#ifndef CHBFILESTREAM_H
#define CHBFILESTREAM_H

#pragma interface
#include "CHBString.h"

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual int size();
    virtual int available();
    virtual int peekBytes(void *data, unsigned size);
    virtual int readBytes(void *data, unsigned size);
};

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual int capacity();
    virtual int free();
    virtual int flush();
    virtual int writeBytes(const void *data, unsigned size);
};

CHBInputStream &operator>>(CHBInputStream &stream, unsigned &value) __asm__("FUN_0805e9d8");
CHBInputStream &operator>>(CHBInputStream &stream, CHBString &value) __asm__("FUN_0807809c");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned &value) __asm__("FUN_0805e9f6");
CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBString &value) __asm__("FUN_08077954");

class CHBIOStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBIOStream();
    virtual ~CHBIOStream();
};

struct CHBFile;

class CHBFileStream : public CHBIOStream {
public:
    enum Mode { READ_TEXT, READ_BINARY, WRITE_TEXT, WRITE_BINARY };

    CHBFileStream(const CHBString &name, Mode mode);
    virtual ~CHBFileStream();
    virtual int size() __asm__("FUN_085a1884");
    virtual int available() __asm__("FUN_085a18b0");
    virtual int readBytes(void *data, unsigned size) __asm__("FUN_085a193c");
    virtual int capacity() __asm__("FUN_085a18a0");
    virtual int free() __asm__("FUN_085a18cc");
    virtual int writeBytes(const void *data, unsigned size) __asm__("FUN_085a1984");
    int isOpen() const __asm__("FUN_085a18f0");
    int getReadBytes() const __asm__("FUN_0859c3a0");
    int getWrittenBytes() const __asm__("FUN_0859c3b0");

private:
    int canTransfer(unsigned size) const { return m_file && size; }
    unsigned computeChecksum() __asm__("FUN_085a19c0");
    void verifyChecksum() __asm__("FUN_085a1a3c");

    CHBFile *m_file;
    int m_readBytes;
    int m_writtenBytes;
    int m_checksumValid;
    CHBString m_name;
    Mode m_mode;
};

#endif
