#ifndef CTEMICPHONEBOOKCTRLAPI_H
#define CTEMICPHONEBOOKCTRLAPI_H

#pragma interface

#include "CHBString.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

struct CtemicphonebookInfo {
    char *name;
    char *correspondingName;
    int type;
    int m_12;
};

class Ctemicphonebookctrlapi : public Ctemicscpapi {
public:
    Ctemicphonebookctrlapi();
    virtual ~Ctemicphonebookctrlapi();
    virtual char **ctrlStrings() __asm__("FUN_0922fcc8");
    virtual const char *name() __asm__("FUN_0922fcdc");
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) __asm__("FUN_0922fcf0");
    virtual void registered() __asm__("FUN_09230518");
    virtual CtemicphonebookInfo *getPhonebooks(int *count) __asm__("FUN_0922fc18");
    virtual int onGetPhonebooks() __asm__("FUN_0922fe60");
    virtual int sendStringArray(const char **strings) __asm__("FUN_092303dc");
    virtual void requestPhonebooks() __asm__("FUN_0922fe70");
    virtual CtemicphonebookInfo *parsePhonebooks(GCFStruct *gcf, unsigned *count) __asm__("FUN_0922ff28");

    int m_140;
    CtemicphonebookInfo *m_phonebooks;
    CtemicscpMutex m_mutex;
    int m_count;
    int m_state;
};

#endif
