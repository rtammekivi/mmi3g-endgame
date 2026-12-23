#ifndef MMI3GAPPLICATION_CNDRCONNECTION_H
#define MMI3GAPPLICATION_CNDRCONNECTION_H

#pragma interface

#include "CInfoXMessage.h"

void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

namespace Ndr {

enum { FirstVersion = 0x1000000, LibraryVersion = 0x2000000, StampVersion = 0x2000002 };

class CNdrConnection {
public:
    CNdrConnection();
    virtual ~CNdrConnection();
    virtual int open(const char *name) = 0;
    virtual int openNotification(const char *name) = 0;
    virtual int close(int descriptor) = 0;
    virtual CInfoXMessage command(int descriptor, const CInfoXMessage &message) = 0;
    virtual int read(int descriptor, int id, CValue &value, int index) = 0;
    virtual int write(int descriptor, int id, int index, CValue &value) = 0;
    virtual int getLibraryVersion(int *major, int *minor, const char **date) = 0;
    virtual int getServerVersion(int *major, int *minor, const char **date) = 0;
    virtual int wait(int descriptor, int timeout) = 0;
    virtual int readNotification(int descriptor, CInfoXMessage &message) = 0;
    virtual int cancel() = 0;
    virtual char *receive(int descriptor, int *status) = 0;
    virtual int checkVersion(int descriptor) = 0;
};

}

#endif
