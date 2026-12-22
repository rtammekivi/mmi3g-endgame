#ifndef CHBSOCKET_H
#define CHBSOCKET_H

#pragma interface

class CSocketAddress {
public:
    CSocketAddress(int family, int port, const char *host);
    ~CSocketAddress();

    int m_family;
    int m_port;
    const char *m_host;
};

struct SocketAddress;

struct SocketInterval {
    int m_seconds;
    int m_microseconds;
};

class CHBSocketTimeout {
public:
    CHBSocketTimeout(int timeout);
    SocketInterval *interval() __asm__("FUN_08c7ace0");

private:
    unsigned long long m_started;
    long long m_remaining;
    SocketInterval m_interval;
};

void hbMakeSocketAddress(const CSocketAddress &address, SocketAddress &result) __asm__("FUN_08c7adb0");
int hbInitSockets() __asm__("FUN_08c7ae14");
void hbReleaseSockets() __asm__("FUN_08c7ae24");
int hbCreateSocket() __asm__("FUN_08c7ae34");
void hbSetSocketBlocking(int socket, int blocking) __asm__("FUN_08c7ae78");
int hbBind(int socket, const CSocketAddress &address) __asm__("FUN_08c7aee0");
int hbListen(int socket, int backlog) __asm__("FUN_08c7af40");
int hbWaitConnection(int socket, int timeout) __asm__("FUN_08c7af5c");
int hbWaitReadable(int socket, int timeout) __asm__("FUN_08c7afd4");
int hbWaitWritable(int socket, int timeout) __asm__("FUN_08c7b04c");
int hbAccept(int socket) __asm__("FUN_08c7b0c4");
int hbConnect(int socket, const CSocketAddress &address) __asm__("FUN_08c7b0dc");
int hbSend(int socket, const void *data, int size) __asm__("FUN_08c7b114");
int hbReceive(int socket, void *data, int size) __asm__("FUN_08c7b12c");

#endif
