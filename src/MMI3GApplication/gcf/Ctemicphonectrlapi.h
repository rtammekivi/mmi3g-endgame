#ifndef CTEMICPHONECTRLAPI_H
#define CTEMICPHONECTRLAPI_H

#pragma interface

#include "CHBString.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

struct CtemicphoneInfo {
    char *name;
    int type;
    int disposition;
};

class Ctemicphonectrlapi : public Ctemicscpapi {
public:
    Ctemicphonectrlapi();
    virtual ~Ctemicphonectrlapi();
    virtual char **ctrlStrings() __asm__("FUN_09232ecc");
    virtual const char *name() __asm__("FUN_09232ee0");
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) __asm__("FUN_09232ef4");
    virtual void registered() __asm__("FUN_09233668");
    virtual CtemicphoneInfo *getPhones(int *count) __asm__("FUN_09232e5c");
    virtual int onGetPhones() __asm__("FUN_0923304c");
    virtual int sendStringArray(const char **strings) __asm__("FUN_0923353c");
    virtual void requestPhones() __asm__("FUN_09233688");
    virtual void requestPhoneList() __asm__("FUN_0923305c");
    virtual CtemicphoneInfo *parsePhones(GCFStruct *gcf, unsigned *count) __asm__("FUN_092330e0");

    int m_140;
    CtemicphoneInfo *m_phones;
    CtemicscpMutex m_mutex;
    int m_count;
    int m_state;
};

#endif
