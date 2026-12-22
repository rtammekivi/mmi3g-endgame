#ifndef CSWDLGPS_H
#define CSWDLGPS_H

#pragma interface

#include "CSWDLDevice.h"

class CSwdlGpsClient;

class CSwdlGpsVersion {
public:
    char m_0[8];
    int m_version;
    char m_12[136];
};

class CSwdlGpsPort {
public:
    CSwdlGpsPort();
    virtual ~CSwdlGpsPort();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int onProgress() = 0;
    virtual int onError() = 0;
    virtual int onFinished() = 0;
    bool isOpen() __asm__("FUN_08fa2238");
    int close() __asm__("FUN_08fa231c");
    void open(int mode, const CHBString &device, int flags) __asm__("FUN_08fa1ee0");
    int readVersion(CSwdlGpsVersion &version) __asm__("FUN_08fa2874");
    void reset() __asm__("FUN_08fa1c84");

private:
    int m_4[53];
};

class CSwdlGps : public CHBServiceBase, public CSPSwdlClientStub, public CSwdlGpsPort, public CASWDLTimerListener {
public:
    CSwdlGps();
    virtual ~CSwdlGps();
    virtual void onRequest() __asm__("FUN_086ab0c8");
    virtual void onTimer(const CSWTimer *timer) __asm__("FUN_086ab0e8");
    virtual int onProgress() __asm__("FUN_086ab2a4");
    virtual int onError() __asm__("FUN_086ab2c0");
    virtual int onFinished() __asm__("FUN_086ab2dc");

private:
    CSwdlGpsClient *m_client;
    CSWTimer m_timer;
};

#endif
