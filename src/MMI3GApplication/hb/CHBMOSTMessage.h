#ifndef CHBMOSTMESSAGE_H
#define CHBMOSTMESSAGE_H

#pragma interface

#include "CHBString.h"

class CHBMOSTInputStream {
public:
    CHBMOSTInputStream &operator>>(int &value) __asm__("FUN_08062310");
    int readByte(unsigned char &value) __asm__("FUN_0805e960");

private:
    void *m_vtable;
};

class CHBMOSTOutputStream {
public:
    CHBMOSTOutputStream &operator<<(const unsigned &value) __asm__("FUN_0806232e");
    int writeByte(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    void *m_vtable;
};

class CHBMOSTStream : public CHBMOSTInputStream, public CHBMOSTOutputStream {
public:
    CHBMOSTStream();
    ~CHBMOSTStream();
    unsigned size() const { return m_size; }
    CHBString &toString(CHBString &text) const __asm__("FUN_0807d6fc");

private:
    char m_8[8];
    unsigned m_size;
    int m_20;
};

class CHBMOSTHeader {
public:
    CHBMOSTHeader(unsigned short deviceId, unsigned short fblockKey, unsigned short functionId, unsigned char operation,
                  unsigned short length);
    CHBMOSTHeader(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId, unsigned short functionId,
                  unsigned char operation, unsigned short length);
    CHBString &toString(CHBString &text) const __asm__("FUN_0808d264");

    unsigned short deviceId() const { return m_deviceId[1] | m_deviceId[0] << 8; }
    unsigned short fblockKey() const { return m_fblockKey[1] | m_fblockKey[0] << 8; }
    unsigned short functionId() const { return m_functionId[1] | m_functionId[0] << 8; }
    unsigned char operation() const { return m_operation; }
    unsigned short length() const { return m_length[1] | m_length[0] << 8; }

private:
    unsigned char m_deviceId[2];
    unsigned char m_fblockKey[2];
    unsigned char m_functionId[2];
    unsigned char m_operation;
    unsigned char m_length[2];
    unsigned short m_10;
};

class CHBMOSTEventData {
public:
    CHBString &toString(CHBString &text) const __asm__("FUN_0808ce2c");

    CHBMOSTHeader m_header;
    CHBMOSTStream m_stream;
    int m_transferType;
    unsigned m_transferControl;
};

class CHBMOSTMessage {
public:
    char m_0[24];
    unsigned short m_contextId;
    char m_26[6];
    unsigned short m_receiverId;
    unsigned m_sender;
    CHBMOSTEventData m_data;
};

#endif
