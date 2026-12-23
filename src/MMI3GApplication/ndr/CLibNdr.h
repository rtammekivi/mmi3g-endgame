#ifndef MMI3GAPPLICATION_CLIBNDR_H
#define MMI3GAPPLICATION_CLIBNDR_H

#pragma interface

#include "CNdrConnection.h"
#include "CNdrMutex.h"

namespace Ndr {

class INdrChannel {
public:
    INdrChannel() {}
    virtual ~INdrChannel();
    virtual int open(const char *command, const char *notification) = 0;
    virtual int close() = 0;
    virtual CInfoXMessage command(const CInfoXMessage &message) = 0;
    virtual int getLibraryVersion(int *major, int *minor, const char **date) = 0;
    virtual int getServerVersion(int *major, int *minor, const char **date) = 0;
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
    virtual int getLibraryVersion(int *major, int *minor, const char **date) __asm__("FUN_08f53f54");
    virtual int getServerVersion(int *major, int *minor, const char **date) __asm__("FUN_08f53fd4");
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
