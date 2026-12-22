#ifndef CCOMRECEIVER_H
#define CCOMRECEIVER_H

#pragma interface

#include "CHBString.h"

class CASWDLCheckedSocketStream;

class CCOMConnection {
public:
    virtual ~CCOMConnection();
    void setBlocking(int blocking) __asm__("FUN_086bda54");

    int m_socket;
};

class CCOMServer {
public:
    CCOMServer();
    virtual ~CCOMServer();
    bool listen() __asm__("FUN_08c7718c");
    CCOMConnection *accept(int timeout) __asm__("FUN_08c773f4");

    int m_4[7];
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
