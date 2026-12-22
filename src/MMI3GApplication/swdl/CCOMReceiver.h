#ifndef CCOMRECEIVER_H
#define CCOMRECEIVER_H

#pragma interface

#include "CHBString.h"

class CASWDLCheckedSocketStream;

class CCOMServer;

class CCOMConnection {
public:
    CCOMConnection();
    CCOMConnection(CCOMServer *server, int socket);
    virtual ~CCOMConnection();
    virtual int isOpen();
    virtual void c3();
    void setBlocking(int blocking) __asm__("FUN_086bda54");
    int open() __asm__("FUN_08c77644");
    void close() __asm__("FUN_08c776fc");

    int m_socket;
    CCOMServer *m_server;

private:
    static int s_count __asm__("d_09a583b8");
};

class CCOMConnectionList {
public:
    void append(void *const &connection) __asm__("FUN_0805f580");

private:
    int m_0[4];
};

class CCOMServer {
public:
    CCOMServer();
    virtual ~CCOMServer();
    int listen() __asm__("FUN_08c7718c");
    CCOMConnection *accept(int timeout) __asm__("FUN_08c773f4");
    void remove(CCOMConnection *connection) __asm__("FUN_08c77518");

    unsigned short m_port;
    CCOMConnectionList m_connections;
    int m_blocking;
    CCOMConnection *m_listener;
    CCOMConnection *m_connection;
};

class CCOMReceiver {
public:
    CCOMReceiver(CCOMServer *const &server);
    virtual ~CCOMReceiver();
    int run() __asm__("FUN_086be220");

private:
    bool isMarker(const unsigned char *data) __asm__("FUN_086bdb38");
    bool isEscapedMarker(const unsigned char *data) __asm__("FUN_086bdbe4");
    int number(int position) __asm__("FUN_086bdce4");
    void remove(int position, int count) __asm__("FUN_086bdc90");
    bool checkMessage(int position, int size) __asm__("FUN_086bdd20");
    bool removeIncomplete() __asm__("FUN_086bde0c");
    bool dispatch() __asm__("FUN_086bdff0");
    void receive(CASWDLCheckedSocketStream &stream, int size) __asm__("FUN_086be0c0");

    int m_4[10];
    CCOMServer *m_server;
    int m_listening;
    unsigned char *m_buffer;
    int m_size;
    int m_capacity;
    int m_offset;
};

#endif
