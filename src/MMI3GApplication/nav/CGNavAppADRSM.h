#ifndef CGNAVAPPADRSM_H
#define CGNAVAPPADRSM_H

#pragma interface

#include "CGNavAppSM.h"

const char *adrModeName(int mode) __asm__("FUN_0833a268");

class CNavAudioManagementProxy {
public:
    static CNavAudioManagementProxy *get(const char *name) __asm__("FUN_08390788");
    void requestConnection(const int &sink, const int &source) __asm__("FUN_08390ab4");
};

class CGNavAppADRInterface {
public:
    CGNavAppADRInterface();
    virtual void onBootstrapEvent(int event) = 0;
    virtual void demute() = 0;
    virtual void repeat(int isDemuted) = 0;
    virtual void setMode(const int &mode) = 0;
    virtual int mode() const = 0;
};

class CGNavAppADRSM : public CGNavAppSM, public CGNavAppADRInterface, public CSGNavAppEventListener {
public:
    enum { ADR_OFF = 0, ADR_MUTED = 1, ADR_ON = 2 };

    CGNavAppADRSM(CGNavAppBase *app, int useAudioManagement);
    virtual ~CGNavAppADRSM();
    virtual void demute() __asm__("FUN_08151058");
    virtual void repeat(int isDemuted) __asm__("FUN_081510e4");
    virtual void setMode(const int &mode) __asm__("FUN_081511ac");
    virtual int mode() const __asm__("FUN_08151304");
    virtual void processEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_081513cc");
    virtual void onBootstrapEvent(int event) __asm__("FUN_08151320");
    virtual void processMode(const int &mode) __asm__("FUN_08151254");
    virtual void releaseAudioFocus() __asm__("FUN_081516c8");
    int isModeOn() const __asm__("FUN_081510c0");

private:
    CNavAudioManagementProxy *m_audioManagement;
    int m_isRepeatRequested;
    int m_isRepeatActive;
    int m_mode;
    int m_isOperable;
    int m_isAudioRequested;
};

#endif
