#ifndef CSGSPEECHHMIDEVICE_H
#define CSGSPEECHHMIDEVICE_H

#pragma interface

#include "CMostServiceImpl.h"

extern const CHBTraceInfo speechHMIDeviceTrace __asm__("d_09d08ccc");

class CSGSpeechHMIDeviceStub {
public:
    CSGSpeechHMIDeviceStub();
    virtual ~CSGSpeechHMIDeviceStub();
    virtual void s2();
    virtual void s3();
    virtual void updateState(const int &state) __asm__("FUN_089c93f8");
    virtual void requestCommand(const CHBString &command);
    virtual void s6();
    virtual void s7();
    virtual void s8();

private:
    char m_4[112];
};

class CspeechhmiListener : public CtemicscpapiListener {
public:
    CspeechhmiListener();
    virtual void onEvent(int event, const CHBString &value);
};

class CspeechhmiReader : public Ctemicscpapi {
public:
    CspeechhmiReader(const char *threadName);
    virtual ~CspeechhmiReader();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
};

class CSGSpeechHMIDevice : public CHBObject,
                           public CSGSpeechHMIDeviceStub,
                           public CspeechhmiListener,
                           public CspeechhmiReader {
public:
    CSGSpeechHMIDevice();
    virtual ~CSGSpeechHMIDevice();
    virtual CtemicscpapiListener *listener();
    virtual void connected(Ctemicscpapi *api);
    virtual void disconnected(Ctemicscpapi *api);
    virtual void requestCommand(const CHBString &command);
    virtual void onEvent(int event, const CHBString &value);
};

#endif
