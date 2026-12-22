#ifndef CTEMICBTHSCTRLAPI_H
#define CTEMICBTHSCTRLAPI_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

extern "C" {
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *p) __asm__("FUN_0807e3c4");
void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
unsigned hbStrlen(const char *s) __asm__("FUN_0804cc08");
char *hbStrcpy(char *to, const char *from) __asm__("FUN_08048cd0");
int hbSprintf(char *to, const char *format, ...) __asm__("FUN_0804bf58");
void hbAssert(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eebc");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_08048f00");
int GCFStruct_CreateEvent(const char *service, const char *name, GCFStruct **gcf) __asm__("FUN_0804c63c");
int GCFFV_GetListSize(GCFFV *list, unsigned *count) __asm__("FUN_0804d27c");
}

extern const char *bthsCtrlStrings[] __asm__("d_09a5cb58");

class CtemicBthsCtrlApi : public Ctemicscpapi, public CtemicscpapiListener {
public:
    CtemicBthsCtrlApi(const char *threadName, const char *serviceName, const char *connectionType);
    virtual ~CtemicBthsCtrlApi();
    virtual char **ctrlStrings() __asm__("FUN_08fd0854");
    virtual const char *name() __asm__("FUN_08fd095c");
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) __asm__("FUN_08fd0ad0");
    virtual void registered() __asm__("FUN_08fd1214");
    virtual char **getBthsList(unsigned *count) __asm__("FUN_08fd079c");
    virtual void sendHuVersion(const char *version) __asm__("FUN_08fd0d50");
    virtual CtemicscpapiListener *listener() __asm__("FUN_08fd0c88");
    virtual int sendStringArray(const char **strings) __asm__("FUN_08fd1080");
    virtual void startConnecting(CtemicscpapiListener *listener) __asm__("FUN_08fd1238");
    virtual void requestInstances() __asm__("FUN_08fd0c98");
    virtual char **parseBthsList(GCFStruct *gcf, unsigned *count) __asm__("FUN_08fd0e10");

private:
    GCFStruct *createEvent(const char *service, const char *name) __asm__("FUN_08fd0974");
    int sendGCF(GCFStruct **gcf) __asm__("FUN_08fd09b8");
    int freeGCF(GCFStruct **gcf) __asm__("FUN_08fd0a5c");

    CHBString m_144;
    CHBString m_service;
    char **m_registrationMsgs;
    char **m_list;
    CtemicscpMutex m_mutex;
    unsigned m_count;
    int m_registered;
};

#endif
