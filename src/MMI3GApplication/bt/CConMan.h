#ifndef CCONMAN_H
#define CCONMAN_H

#pragma interface

#include "CEnumName.h"
#include "CHBTrace.h"
#include "CSPHCarServiceClientBase.h"
#include "CSPHTelephonyClientBase.h"
#include "CSPHBluetoothClientBase.h"
#include "CSPHBtPresCtrlClientBase.h"
#include "CSPHBluetoothPrioManagementClientBase.h"

class CInterfaceVersion;
class CHBTimerListener;

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

int operator==(int id, const CHBTimer &timer) __asm__("FUN_080949b0");

struct CHBTimerEvent {
    int m_0[5];
    int m_timerId;
};

class CSPHConManStub {
public:
    CSPHConManStub();
    virtual ~CSPHConManStub();
    virtual void dispatch(CHBMessage *message);
    virtual void getInterfaceVersion();
    virtual void requestStartup();
    virtual void responseStartup();
    virtual void onConnect();
    virtual void onDisconnect();

private:
    int m_4[26];
};

class CHBThreadAccess {
public:
    CHBThreadAccess();
    virtual ~CHBThreadAccess();

private:
    int m_4[4];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(const CHBTimerEvent &event) = 0;

private:
    int m_4[3];
};

struct CTelCallListInfo {
    int m_count;
};

class CConMan : public CSPHConManStub,
                public CHBThreadAccess,
                public CHBTimerListener,
                public CSPHCarServiceClientBase,
                public CSPHTelephonyClientBase,
                public CSPHBluetoothClientBase,
                public CSPHBtPresCtrlClientBase,
                public CSPHBluetoothPrioManagementClientBase {
public:
    CConMan();
    virtual ~CConMan();
    virtual void processEvent(const CHBTimerEvent &event) __asm__("FUN_088abec4");
    virtual void onClampSignalUpdate(const int &clampS, const int &validity) __asm__("FUN_088abf60");
    virtual void onActivationStateUpdate(const int &state, const int &validity) __asm__("FUN_088ac3bc");
    virtual void onCallListUpdate(const CTelCallListInfo &calls, const int &validity) __asm__("FUN_088ac470");
    virtual void onHandsfreeModeUpdate(const int &mode, const int &validity) __asm__("FUN_088ac554");
    virtual void requestSetHandsFreeModeFailed(int error) __asm__("FUN_088ac608");
    virtual void onActiveConnectionUpdate(const int &telDevice, const int &validity) __asm__("FUN_088ac068");
    virtual void requestDisconnectServiceFailed(int error) __asm__("FUN_088ac744");
    virtual void onError(int error) __asm__("FUN_088ac6e0");
    virtual void prepareDisconnectBtTel(bool failed) __asm__("FUN_088ac0d8");
    virtual void disconnectBtTel() __asm__("FUN_088ac290");

private:
    CHBTimer mTimerSwitchHfp;
    int mTelDevice;
    int mbTelOn;
    int mbActiveCalls;
    int mbClampS;
    int mbSwitchHfp;
    int mHfMode;
};

const char *conManEnumName(const CEnumName *table, int value) __asm__("FUN_088abdd0");

extern CConMan *conMan __asm__("d_09a5024c");
extern const CEnumName validityNames[] __asm__("d_09693fa4");
extern const CEnumName handsFreeModeNames[] __asm__("d_09693fec");
extern const CEnumName activationStateNames[] __asm__("d_09694024");
extern const CEnumName telDeviceNames[] __asm__("d_09694094");

#endif
