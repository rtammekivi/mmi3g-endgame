#ifndef CSWDLDVD_H
#define CSWDLDVD_H

#pragma interface

#include "CSGDriveControlClientBase.h"
#include "CSWDLDevice.h"

class CSwdlDvdClient;

class CSwdlDriveInfo {
public:
    char m_0[16];
    CHBString m_version;
};

class CSwdlDvd : public CHBServiceBase,
                 public CSPSwdlClientStub,
                 public CSGDriveControlClientBase,
                 public CASWDLTimerListener {
public:
    CSwdlDvd();
    virtual ~CSwdlDvd();
    virtual void onRequest() __asm__("FUN_086b0cbc");
    virtual void onTimer(const CSWTimer *timer) __asm__("FUN_086b0cdc");
    virtual void responseDriveInfo(const CSwdlDriveInfo &info) __asm__("FUN_086b0ef4");
    virtual void responseInit() __asm__("FUN_086b0d94");

private:
    void parseVersion(const CHBString &text, unsigned &hwIndex, unsigned &swVersion) __asm__("FUN_086b0e1c");

    int m_driveInfoReceived;
    int m_initialized;
    CSwdlDvdClient *m_client;
    CSWTimer m_timer;
};

#endif
