#ifndef CHBMOSTOVERIPSERVERSOCKET_H
#define CHBMOSTOVERIPSERVERSOCKET_H

#pragma interface

#include "CHBMostOverIPProtocol.h"
#include "CHBLogger.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();
void operator delete(void *object);

class CTcpServerSocket;

class CTcpConnection {
public:
    CTcpConnection();
    virtual ~CTcpConnection();

private:
    int m_socket;
    CTcpServerSocket *m_server;
};

class CTcpServerSocket {
public:
    CTcpServerSocket(unsigned short port, int isBlocking);
    virtual ~CTcpServerSocket();
    int listen() __asm__("FUN_08c7718c");
    int isConnected() const __asm__("FUN_08c77248");
    CTcpConnection *accept(int timeout) __asm__("FUN_08c773f4");
    void remove(CTcpConnection *connection) __asm__("FUN_08c77518");
    void close() __asm__("FUN_08c772f4");

private:
    int m_4[7];
};

class CMoipMutex {
public:
    CMoipMutex(int isRecursive, int isShared);
    ~CMoipMutex();
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0[2];
};

class CMoipMutexLock {
public:
    CMoipMutexLock(CMoipMutex &mutex) : m_mutex(mutex) { m_mutex.lock(); }
    ~CMoipMutexLock() { m_mutex.unlock(); }

private:
    CMoipMutex &m_mutex;
};

class CHBMostOverIPServerSocket : public IMoipServerSocket {
public:
    CHBMostOverIPServerSocket(unsigned short port);
    virtual ~CHBMostOverIPServerSocket();
    virtual int connect() __asm__("FUN_08df5eac");
    virtual CMoipSocketStream *stream();
    virtual void disconnect(int isLocking) __asm__("FUN_08df5d24");
    virtual int port();

private:
    CTcpServerSocket m_server;
    CTcpConnection m_unconnected;
    CMoipSocketStream *m_stream;
    CTcpConnection *m_connection;
    CMoipMutex m_mutex;
    CHBLogger m_log;
};

#endif
