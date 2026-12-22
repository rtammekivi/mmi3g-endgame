#ifndef CDSISTREAM_H
#define CDSISTREAM_H

#include "CDSIVector.h"
#include "CHBIOStream.h"

#pragma interface

struct CDSIStreamState {
    CDSIStreamState(int state) : m_endMagic(0), m_owner(s_owner), m_state(state), m_time(now()) {}
    static unsigned now() __asm__("FUN_080807ac");
    static int s_owner __asm__("d_09a3959c");

    short m_endMagic;
    int m_owner;
    int m_state;
    unsigned m_time;
};

class CDSIStream : public CDSIVector {
public:
    enum { MAGIC = 0x5a5a, MAGIC_END = 0xa5a5, VERSION = 0x102, HEADER_SIZE = 32 };
    enum { EMPTY = 101, HEADER_READ = 102, COMPLETE = 103, INVALID = 104, DONE = 105, ALLOCATED = 200, FILLED = 201, WRITTEN = 202 };

    CDSIStream(int size);
    CDSIStream(short clientType, short clientId, int proxyType, short stubType, int stubId, int size);
    virtual ~CDSIStream();
    bool read(CHBInputStream *in) __asm__("FUN_08700da0");
    bool write(CHBOutputStream *out) __asm__("FUN_08701304");
    CHBString toString(bool withData) const __asm__("FUN_08701228");
    void encodeAttribute(int id, const CHBString &value, int flags) __asm__("FUN_08700d14");
    void putInt32(int value) __asm__("FUN_08700a80");
    void putString(const CHBString &value) __asm__("FUN_08700aa8");
    void reset() __asm__("FUN_08700d7c");
    void prepare() __asm__("FUN_087011ec");
    void putInt16(short value) __asm__("FUN_08703dcc");
    void setType(int proxyType, short stubType)
    {
        m_proxyType = proxyType;
        m_stubType = stubType;
    }
    short type() const { return m_stubType; }
    bool isInvalid() const { return m_state.m_state == INVALID; }
    int headerSize() const __asm__("FUN_086fcee4");

private:
    short m_magic;
    short m_version;
    short m_clientType;
    short m_clientId;
    int m_proxyType;
    short m_stubType;
    int m_stubId;
    signed char m_asyncPriority;
    signed char m_syncPriority;
    long long m_time;
    short m_checksum;
    int m_payloadSize;
    CDSIStreamState m_state;
};

#endif
