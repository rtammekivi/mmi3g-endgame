#ifndef CSCPOBJECTPUSHCTRLAPI_H
#define CSCPOBJECTPUSHCTRLAPI_H

#pragma interface

#include "CHBString.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

class CscpObjectPushCtrlApi : public Ctemicscpapi {
public:
    CscpObjectPushCtrlApi();
    virtual ~CscpObjectPushCtrlApi();
    virtual char **ctrlStrings() __asm__("FUN_0922e2f8");
    virtual const char *name() __asm__("FUN_0922e30c");
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) __asm__("FUN_0922e320");
    virtual void registered() __asm__("FUN_0922e814");
    virtual char **getVCards(int *count) __asm__("FUN_0922e288");
    virtual int onGetVCards() __asm__("FUN_0922e460");
    virtual int sendStringArray(const char **strings) __asm__("FUN_0922e6e8");
    virtual void requestVCards() __asm__("FUN_0922e834");
    virtual void requestVCardList() __asm__("FUN_0922e470");
    virtual char **parseVCards(GCFStruct *gcf, unsigned *count) __asm__("FUN_0922e4f4");

    int m_140;
    char **m_vcards;
    CtemicscpMutex m_mutex;
    int m_count;
    int m_state;
};

#endif
