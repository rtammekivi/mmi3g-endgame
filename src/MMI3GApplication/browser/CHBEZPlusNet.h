#ifndef CHBEZPLUSNET_H
#define CHBEZPLUSNET_H

#pragma interface

#include "CBrowserGuard.h"
#include "CHBEZPlusDNS.h"
#include "CHBString.h"
#include "CHBTrace.h"

class CHBFileLog {
public:
    CHBFileLog(const CHBString &name);
    ~CHBFileLog();
    void write(const char *data, int length, int start) __asm__("FUN_08f6f258");

private:
    int m_0[3];
};

class CBrowserSocketList {
public:
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_08073230");
    int indexOf(const int &socket) const __asm__("FUN_08080b28");
    void append(const int &socket) __asm__("FUN_0806dfe8");
    void remove(int first, int last) __asm__("FUN_08080b58");
    void resize(int count, const int &value = 0) __asm__("FUN_0806de7c");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct CBrowserConnection {
    CBrowserConnection();

    int m_socket;
    CHBString m_address;
    int m_port;
    int m_state;
};

class CBrowserConnectionList {
public:
    int count() const { return m_count; }
    CBrowserConnection &operator[](int index) __asm__("FUN_0839e12c");
    void append(const CBrowserConnection &connection) __asm__("FUN_083c59f4");
    void remove(int first, int last) __asm__("FUN_0839e788");
    void clear() __asm__("FUN_0839e9d0");

private:
    int m_count;
    int m_capacity;
    CBrowserConnection *m_data;
    CBrowserConnection m_default;
};

class CHBEZPlusNet {
public:
    virtual int vf0();
    virtual int vf1();
    virtual int openTcp(int domain) __asm__("FUN_083c4c28");
    virtual void closeTcp(int socket) __asm__("FUN_083c55f0");
    virtual int isTcpConnected(int socket) __asm__("FUN_083c540c");
    virtual int canReadWriteTcp(int socket, int direction) __asm__("FUN_083c4cec");
    virtual int connectTcp(int socket, const CBrowserAddress *address, int port) __asm__("FUN_083c5e94");
    virtual int readTcp(int socket, char *data, int length) __asm__("FUN_083c5ae0");
    virtual int writeTcp(int socket, const char *data, int length) __asm__("FUN_083c4e58");
    virtual int openUdp(int domain) __asm__("FUN_083c4fd4");
    virtual int vf10();
    virtual int vf11();
    virtual int sendUdp(int socket, const char *data, int length, const CBrowserAddress *address, int port)
        __asm__("FUN_083c516c");
    virtual int receiveUdp(int socket, char *data, int length, CBrowserAddress *address, int *port)
        __asm__("FUN_083c5298");
    virtual ~CHBEZPlusNet();
    int findConnection(int socket) __asm__("FUN_083c53b8");
    int isReading(int socket) __asm__("FUN_083c5578");

private:
    CHBFileLog *m_log;
    CBrowserSocketList *m_reading;
    CBrowserConnectionList *m_connecting;
    CBrowserMutex *m_readingMutex;
    CBrowserMutex *m_connectingMutex;
    int m_queue;
};

#endif
