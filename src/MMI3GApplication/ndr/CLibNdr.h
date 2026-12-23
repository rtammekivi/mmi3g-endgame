#ifndef MMI3GAPPLICATION_CLIBNDR_H
#define MMI3GAPPLICATION_CLIBNDR_H

#pragma interface

#include "CInfoXMessage.h"
#include "CNdrMutex.h"

void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

namespace Ndr {

class CNdrConnection {
public:
    virtual ~CNdrConnection();
    virtual int open(const char *name);
    virtual int openNotification(const char *name);
    virtual int close(int descriptor);
    virtual CInfoXMessage command(int descriptor, const CInfoXMessage &message);
    virtual int send(int descriptor, const void *data, int length);
    virtual int receive(int descriptor, void *data, int length);
    virtual int getDescriptors(int *read, int *write, int *except);
    virtual int getSignals(int *read, int *write, int *except);
    virtual int wait(int descriptor, int timeout);
    virtual int readNotification(int descriptor, CInfoXMessage &message);
};

class CLibSocket : public CNdrConnection {
public:
    CLibSocket();

private:
    char m_data[460];
};

class CLibResMgr : public CNdrConnection {
public:
    CLibResMgr();

private:
    char m_data[40];
};

class INdrChannel {
public:
    INdrChannel() {}
    virtual ~INdrChannel();
    virtual int open(const char *command, const char *notification) = 0;
    virtual int close() = 0;
    virtual CInfoXMessage command(const CInfoXMessage &message) = 0;
    virtual int getDescriptors(int *read, int *write, int *except) = 0;
    virtual int getSignals(int *read, int *write, int *except) = 0;
    virtual int wait(int timeout) = 0;
    virtual int readNotification(CInfoXMessage &message) = 0;
};

class CLibNdr : public INdrChannel {
public:
    CLibNdr();
    virtual ~CLibNdr();
    virtual int open(const char *command, const char *notification) __asm__("FUN_08f53b68");
    virtual int close() __asm__("FUN_08f53dbc");
    virtual CInfoXMessage command(const CInfoXMessage &message) __asm__("FUN_08f53e70");
    virtual int getDescriptors(int *read, int *write, int *except) __asm__("FUN_08f53f54");
    virtual int getSignals(int *read, int *write, int *except) __asm__("FUN_08f53fd4");
    virtual int wait(int timeout) __asm__("FUN_08f54054");
    virtual int readNotification(CInfoXMessage &message) __asm__("FUN_08f540a4");

private:
    int m_mode;
    CNdrConnection *m_connection;
    int m_command;
    int m_notification;
    CNdrMutex m_mutex;
    CNdrMutex m_dataMutex;
};

INdrChannel *createChannel() __asm__("FUN_08f539e0");
void destroyChannel(INdrChannel *channel) __asm__("FUN_08f53930");

}

#endif
