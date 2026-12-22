#ifndef CSCPOBJECTPUSHAPI_H
#define CSCPOBJECTPUSHAPI_H

#pragma interface

#include "CHBString.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

class CscpObjectPushApiListener : public CtemicscpapiListener {
public:
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual int respReceiveGetData(int rc, CtemicscpCallback *cookie, char *data, unsigned length, int more);
    virtual int respReceiveAccept(int rc, CtemicscpCallback *cookie);
    virtual void reserved9();
    virtual int eventReceiveStatus(int rc, CtemicscpCallback *cookie, int status, int type, int size, CHBString name);
};

class CscpObjectPushApi : public Ctemicscpapi {
public:
    CscpObjectPushApi(const char *connection, const char *service);
    virtual ~CscpObjectPushApi();
    virtual char **ctrlStrings() __asm__("FUN_0922ea28");
    virtual const char *name() __asm__("FUN_0922eb58");
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) __asm__("FUN_0922f768");
    virtual void registered() __asm__("FUN_0922f010");
    void parseObjectPushErrorcode(GCFStruct *gcf, int *rc) __asm__("FUN_0922e928");
    void sendRegisterEvent() __asm__("FUN_0922ef04");
    int onReceiveAbort(CtemicscpCallback *cookie) __asm__("FUN_0922f0b4");
    int onReceiveGetData(CtemicscpCallback *cookie, int blocksize) __asm__("FUN_0922f18c");
    int onReceiveAccept(CtemicscpCallback *cookie, int accept) __asm__("FUN_0922f2a0");
    int decodeHex(const char *hex, char **data, unsigned *length) __asm__("FUN_0922f3a4");
    void respSetEventDestination(CscpObjectPushApiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0922ec08");
    void respReceiveAccept(CscpObjectPushApiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0922eb94");
    void respReceiveGetData(CscpObjectPushApiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0922f4dc");
    void eventReceiveStatus(CscpObjectPushApiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0922f5e0");

    CHBString *m_connection;
    int m_144;
    CHBString *m_service;
    char **m_ctrlStrings;
};

#endif
