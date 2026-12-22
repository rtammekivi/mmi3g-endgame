#ifndef CSWDLINICTARGET_H
#define CSWDLINICTARGET_H

#include "CSwdlTargetBases.h"

#pragma interface

class CSwdlDevCtrlClient {
public:
    CSwdlDevCtrlClient();
    ~CSwdlDevCtrlClient();
    virtual void client0();
    int m_size;
};

class CSwdlInicProgress {
public:
    CSwdlInicProgress();
    ~CSwdlInicProgress();
    int accept(int job) __asm__("FUN_086ed146");
    int isLast() __asm__("FUN_086ed15c");
    void abort() __asm__("FUN_086ed11a");
    int m_0[4];
};

class CSwdlInicTarget : public CSwdlTargetBase, public CSwdlDevCtrlClient {
public:
    CSwdlInicTarget(const CHBString &name, int kind);
    virtual ~CSwdlInicTarget();
    virtual void activate();

    void startDriver() __asm__("FUN_086d1344");
    void updateProgress(int job) __asm__("FUN_086d1410");
    void openFirmware(int part, int size) __asm__("FUN_086d0f50");
    void resetVersion() __asm__("FUN_086d14fc");
    void progress(int state) __asm__("FUN_086d11e4");

    CSwdlWorker *m_worker;
    CSwdlDeviceVersion m_version;
    CASWDLString m_name;
    CSwdlInicProgress m_progress;
};

#endif
