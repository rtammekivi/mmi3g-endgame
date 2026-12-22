#ifndef CTEMICMICROPHONEAPI_H
#define CTEMICMICROPHONEAPI_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

extern "C" {
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_08048f00");
int hbAtoi(const char *s) __asm__("FUN_0804c9d8");
}

class CtemicmicrophoneapiListener : public CtemicscpapiListener {
public:
    virtual int onModeMicPreProcessing(int failed, CtemicscpCallback *callback);
    virtual int onMicClippingStatistic(int clipped, int samples, int channel, int failed,
                                        CtemicscpCallback *callback);
    virtual int onSendMuteSwitch(int failed, CtemicscpCallback *callback);
};

class Ctemicmicrophoneapi : public Ctemicscpapi {
public:
    Ctemicmicrophoneapi(const char *threadName);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) __asm__("FUN_08fe3fbc");
    int modeMicPreProcessing(CtemicscpCallback *callback, const CHBString &mode, const CHBString &option)
        __asm__("FUN_08fe38e4");
    int micClippingStatistic(CtemicscpCallback *callback, int channel) __asm__("FUN_08fe39e0");
    int sendMuteSwitch(CtemicscpCallback *callback, const CHBString &value) __asm__("FUN_08fe3af8");

private:
    void onSendMuteSwitch(CtemicmicrophoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *callback)
        __asm__("FUN_08fe3bf8");
    void onModeMicPreProcessing(CtemicmicrophoneapiListener *listener, GCFStruct *gcf,
                                CtemicscpCallback *callback) __asm__("FUN_08fe3c98");
    void onMicClippingStatistic(CtemicmicrophoneapiListener *listener, GCFStruct *gcf,
                                CtemicscpCallback *callback) __asm__("FUN_08fe3d38");
};

#endif
