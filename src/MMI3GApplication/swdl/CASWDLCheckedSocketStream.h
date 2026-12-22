#ifndef CASWDLCHECKEDSOCKETSTREAM_H
#define CASWDLCHECKEDSOCKETSTREAM_H

#pragma interface

#include "CHBString.h"

class CCOMChannel;
class CCOMConnection;

class CCOMStream {
public:
    CCOMStream();
    virtual ~CCOMStream();
};

class CCOMInput;

CCOMStream &operator<<(CCOMStream &stream, const CHBString &value) __asm__("FUN_08077954");
CCOMStream &operator<<(CCOMStream &stream, const int &value) __asm__("FUN_0806232e");
CCOMStream &operator<<(CCOMStream &stream, const unsigned &value) __asm__("FUN_0805edb2");
CCOMStream &operator<<(CCOMStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");
CCOMStream &operator<<(CCOMStream &stream, const bool &value) __asm__("FUN_080ee4d2");
CCOMStream &operator<<(CCOMStream &stream, const long &value) __asm__("FUN_0805e9f6");
CCOMStream &operator<<(CCOMStream &stream, const unsigned long &value) __asm__("FUN_0805e9ba");
CCOMStream &operator<<(CCOMStream &stream, const long long &value) __asm__("FUN_08158a72");
CCOMInput &operator>>(CCOMInput &stream, unsigned char &value) __asm__("FUN_0805e960");
CCOMInput &operator>>(CCOMInput &stream, unsigned short &value) __asm__("FUN_0805e99c");
CCOMInput &operator>>(CCOMInput &stream, long &value) __asm__("FUN_0805e9d8");
CCOMInput &operator>>(CCOMInput &stream, int &value) __asm__("FUN_08062310");
CCOMInput &operator>>(CCOMInput &stream, CHBString &value) __asm__("FUN_0807809c");

class CCOMInputStream {
public:
    CCOMInputStream();
    virtual ~CCOMInputStream();
};

class CHBSocketStream : public CCOMInputStream, public CCOMStream {
public:
    CHBSocketStream();
    virtual ~CHBSocketStream();
    int read(void *buffer, int size) __asm__("FUN_08c770cc");
    int write(const void *data, int size) __asm__("FUN_08c77084");
    int isConnected() __asm__("FUN_08c7705e");

private:
    CCOMConnection *m_connection;
};

class CASWDLCheckedSocketStream : public CHBSocketStream {
public:
    enum { Request, Reply, Version };

    CASWDLCheckedSocketStream(CCOMConnection *connection, int kind);
    virtual ~CASWDLCheckedSocketStream();
    void send(int flags) __asm__("FUN_086be980");
    int readBytes(void *buffer, int size) __asm__("FUN_086be640");
    int writeBytes(const void *data, int size) __asm__("FUN_086be674");
    const char *receive(unsigned size) __asm__("FUN_086be73c");
    void escapeMarkers() __asm__("FUN_086be7c8");
    int transmit(const char *data, unsigned size) __asm__("FUN_086be8b0");

private:
    int m_socket;
    unsigned char *m_sendBuffer;
    int m_sendSize;
    int m_sendCapacity;
    char *m_receiveBuffer;
    unsigned m_received;
    unsigned m_receiveCapacity;
    int m_kind;
};

class CCOMPeer {
public:
    CCOMPeer();
    virtual ~CCOMPeer();
    CCOMConnection *connection() __asm__("FUN_086bd118");

    CHBString m_name;
};

class CCOMStringList {
public:
    CCOMStringList(const CCOMStringList &other);
    ~CCOMStringList();
    CCOMStream &write(CCOMStream &stream) const __asm__("FUN_0806c720");

private:
    int m_0[4];
};

class CCOMNameList {
public:
    CCOMNameList();
    ~CCOMNameList();
    CCOMInput &read(CCOMInput &stream) __asm__("FUN_084454b8");

private:
    int m_0[4];
};

class CCOMByteList {
public:
    CCOMByteList();
    CCOMInput &read(CCOMInput &stream) __asm__("FUN_0808c5b4");
    CCOMByteList(const CCOMByteList &other);
    ~CCOMByteList();
    CCOMStream &write(CCOMStream &stream) const __asm__("FUN_0808c4d8");

private:
    int m_0[4];
};

class CCOMVersionList {
public:
    CCOMVersionList(const CCOMVersionList &other);
    ~CCOMVersionList();
    CCOMStream &write(CCOMStream &stream) const __asm__("FUN_080ec7f4");

private:
    int m_0[4];
};

class CCOMNumberList {
public:
    CCOMNumberList(const CCOMNumberList &other);
    ~CCOMNumberList();
    CCOMStream &write(CCOMStream &stream) const __asm__("FUN_0832de64");

private:
    int m_0[4];
};

inline CCOMStream &operator<<(CCOMStream &stream, CCOMStringList list)
{
    return list.write(stream);
}

inline CCOMStream &operator<<(CCOMStream &stream, CCOMByteList list)
{
    return list.write(stream);
}

inline CCOMStream &operator<<(CCOMStream &stream, CCOMVersionList list)
{
    return list.write(stream);
}

inline CCOMStream &operator<<(CCOMStream &stream, CCOMNumberList list)
{
    return list.write(stream);
}

#endif
