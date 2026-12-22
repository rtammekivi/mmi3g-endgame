#ifndef CHBLOGDEVSTREAM_H
#define CHBLOGDEVSTREAM_H

#pragma interface

#include "CHBLogFuncBase.h"
#include "CHBString.h"

void *memcpyFWWrap(void *to, const void *from, unsigned size) __asm__("FUN_08defb3c");
void *memsetFWWrap(void *to, int value, unsigned size) __asm__("FUN_08defbb0");
const unsigned char *streamBytes(const CHBMessageStream *stream) __asm__("FUN_0807d964");

class CHBLogdevStream : public CHBMessageStream {
public:
    CHBLogdevStream(int capacity);
    CHBLogdevStream(const CHBLogdevStream &other);
    virtual ~CHBLogdevStream();
    virtual int size();
    virtual int available();
    virtual int peekBytes(void *data, int size);
    virtual int readBytes(void *data, int size);

    virtual void rewindStream();
    virtual int position();
    virtual int skipBytes(int size);
    virtual void clearStream();

    int store(const void *data, int size) __asm__("FUN_08deff34");
    int store(const CHBMessageStream &stream) __asm__("FUN_08deff94");
    int append(const void *data, int size) __asm__("FUN_08defff8");
    int appendBytes(const void *data, int size) __asm__("FUN_08df0032");
    int memCopyToBytePtr(void *data, int size, int &copied, unsigned offset) const __asm__("FUN_08df006c");
    CHBString &toHex(CHBString &text, int maxBytes) const __asm__("FUN_08df0118");
    void writeVal(unsigned char val) __asm__("FUN_08df01a0");
    int writeHex(const CHBString &digits) __asm__("FUN_08df01d0");
    void readVal(unsigned char &val) __asm__("FUN_08df0278");
    void readVal(unsigned short &val) __asm__("FUN_08df02ec");
    void writeVal(signed char val) __asm__("FUN_08df0460");
    void writeVal(unsigned short val) __asm__("FUN_08df04ac");
    void writeVal(unsigned val) __asm__("FUN_08df0500");
    void writeVal(int val) __asm__("FUN_08df0550");
    void writeUtf8(const CHBString &text) __asm__("FUN_08df0564");
    void writeLatin1(const CHBString &text) __asm__("FUN_08df05b4");
    void writeAscii(const CHBString &text) __asm__("FUN_08df073c");
    void writeVal(const CHBLogdevStream &val, int withSize) __asm__("FUN_08df07d4");
    void writeVal(unsigned short streamSize, const CHBLogdevStream &val) __asm__("FUN_08df0868");
    void reset(int position) __asm__("FUN_08df0938");
    void empty() __asm__("FUN_081ede1c");
    int operator==(const CHBLogdevStream &other) const __asm__("FUN_08df09a4");

    const unsigned char *bytes() const { return streamBytes(this); }

private:
    int m_24;
    int m_failed;
    int m_encoding;
};

#endif
