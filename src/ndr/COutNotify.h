#ifndef NDR_COUTNOTIFY_H
#define NDR_COUTNOTIFY_H

#pragma interface

#include "CContainer.h"

class COutNotify : public CContainer {
public:
    COutNotify(int id, const char *name, const char *b);
    virtual ~COutNotify();
    virtual int acceptListener(CIOSObject *o) __asm__("FUN_0805edc0");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0805ee38");
    virtual void send(const void *buf, unsigned n) __asm__("FUN_0805ee04");

    int removeClient(CIOSObject *o) __asm__("FUN_0805edd0");
    int addClient(CIOSObject *o) __asm__("FUN_0805f250");
    int sendData() __asm__("FUN_0805ef14");

    TList<CIOSObject *> mClients;
};

#endif
