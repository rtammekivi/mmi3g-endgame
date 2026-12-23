#ifndef MMI3GAPPLICATION_CCLIENTSOCKET_H
#define MMI3GAPPLICATION_CCLIENTSOCKET_H

#pragma interface

#include "CSocketBase.h"

struct SocketAddress {
    unsigned char m_length;
    unsigned char m_family;
    unsigned short m_port;
    unsigned m_address;
    char m_zero[8];
};

class CClientSocket : public CSocketBase {
public:
    CClientSocket(int host = 0, int port = 0, int timeout = 0);
    virtual ~CClientSocket();

    int write(int id, const void *data, int length) __asm__("FUN_08f553f8");
    int read(void *data, int length) __asm__("FUN_08f55444");
    int disconnect() __asm__("FUN_08f55494");
    int connect(const unsigned *address, int port, int timeout) __asm__("FUN_08f554bc");
    int connect(const char *host, int port, int timeout) __asm__("FUN_08f55574");
    int init() __asm__("FUN_08f555e4");
    int open(const char *name, int port = 0, int timeout = 0) __asm__("FUN_08f55648");
    int waitForData(int timeout) __asm__("FUN_08f5574c");

private:
    int m_port;
    char m_host[256];
    SocketAddress m_address;
};

#endif
