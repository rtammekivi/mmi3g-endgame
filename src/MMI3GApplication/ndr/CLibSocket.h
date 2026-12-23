#ifndef MMI3GAPPLICATION_CLIBSOCKET_H
#define MMI3GAPPLICATION_CLIBSOCKET_H

#pragma interface

#include "CClientSocket.h"
#include "CNdrConnection.h"
#include "CNdrTelegramBuffer.h"

namespace Ndr {

class CLibSocket : public CNdrConnection {
public:
    CLibSocket();
    virtual ~CLibSocket();
    virtual int open(const char *name) __asm__("FUN_08f543a0");
    virtual int openNotification(const char *name) __asm__("FUN_08f54110");
    virtual int close(int descriptor) __asm__("FUN_08f5433c");
    virtual CInfoXMessage command(int descriptor, const CInfoXMessage &message) __asm__("FUN_08f54434");
    virtual int read(int descriptor, int id, CValue &value, int index) __asm__("FUN_08f55068");
    virtual int write(int descriptor, int id, int index, CValue &value) __asm__("FUN_08f54f38");
    virtual int getLibraryVersion(int *major, int *minor, const char **date) __asm__("FUN_08f54a90");
    virtual int getServerVersion(int *major, int *minor, const char **date) __asm__("FUN_08f54ab4");
    virtual int wait(int descriptor, int timeout) __asm__("FUN_08f54adc");
    virtual int readNotification(int descriptor, CInfoXMessage &message) __asm__("FUN_08f54b60");
    virtual int cancel() __asm__("FUN_08f54a80");
    virtual char *receive(int descriptor, int *status) __asm__("FUN_08f55154");
    virtual int checkVersion(int descriptor) __asm__("FUN_08f551e0");
    int readReply(int descriptor, CInfoXMessage &message) __asm__("FUN_08f54d5c");

private:
    CClientSocket m_socket;
    CNdrMutex m_mutex;
    int m_isOpen;
    int m_reserved;
    int m_major;
    int m_minor;
    const char *m_date;
    char *m_memory;
    CNdrTelegramBuffer m_buffer;
    int m_needsData;
    int m_hasStamps;
};

}

#endif
