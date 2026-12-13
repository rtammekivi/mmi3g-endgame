#ifndef NDR_CSERVERSOCKETTASK_H
#define NDR_CSERVERSOCKETTASK_H

#pragma interface

#include <netinet/in.h>
#include "CContainer.h"
#include "CThread.h"
#include "CSocketBase.h"

class CIOSSocket : public CIOSObject {
public:
    CIOSSocket(int id);
    CIOSSocket(int id, int fd);
    virtual ~CIOSSocket();
    void receive(int n, const char *buf) __asm__("FUN_080602f0");

    char m108[60];
    CSocketBase mSock;
    char m208[100];
};

class CServerSocketTask : public CContainer, public CThreadOwner {
public:
    CServerSocketTask(int id, const char *name, const char *b, int port, int prio, int policy);
    virtual ~CServerSocketTask();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_080570cc");
    virtual const char *className() __asm__("FUN_08057068");
    virtual int threadInit() __asm__("FUN_0805746c");
    virtual int threadRun() __asm__("FUN_08057914");
    virtual void threadExit(int timeout) __asm__("FUN_080575cc");
    virtual CThread *thread() __asm__("FUN_080570a0");
    virtual int setPort(const char *s) __asm__("FUN_080571a0");
    virtual int send(int id, const void *buf, int len) __asm__("FUN_080571f0");
    virtual int v43() __asm__("FUN_08057214");
    virtual int closeClient(int fd) __asm__("FUN_08057224");
    virtual void setMaxClients(int n) __asm__("FUN_080570b8");

    int bind(int family, int port) __asm__("FUN_08057244");
    int listen(int *backlog) __asm__("FUN_08057308");
    int checkFD() __asm__("FUN_0805739c");
    int accept(struct sockaddr *addr, int *len) __asm__("FUN_08057528");

    CThread mThread;
    CSocketBase mSock;
    TList<CIOSObject *> mClients;
    int mPort;
    int mBacklog;
    struct sockaddr_in mAddr;
    char mBuf[0x4000];
    int mCount;
    int mMaxClients;
};

#endif
