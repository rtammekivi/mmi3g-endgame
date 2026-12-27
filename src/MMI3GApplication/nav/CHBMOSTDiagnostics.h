#ifndef CHBMOSTDIAGNOSTICS_H
#define CHBMOSTDIAGNOSTICS_H

#pragma interface

#include "CHBMOSTSubsystem.h"

struct CHBUnacknowledgedMessage {
    CHBUnacknowledgedMessage();
    ~CHBUnacknowledgedMessage();
    CHBUnacknowledgedMessage &operator=(const CHBUnacknowledgedMessage &other) __asm__("FUN_08deb624");
    int operator==(const CHBUnacknowledgedMessage &other) const __asm__("FUN_08deb672");

    int count;
    unsigned deviceId;
    unsigned char fblockId;
    unsigned char instanceId;
    unsigned functionId;
    unsigned char opType;
};

struct CHBUnansweredMessage {
    CHBUnansweredMessage();
    ~CHBUnansweredMessage();
    CHBUnansweredMessage &operator=(const CHBUnansweredMessage &other) __asm__("FUN_08deb700");
    int operator==(const CHBUnansweredMessage &other) const __asm__("FUN_08deb758");

    int count;
    unsigned short deviceId;
    unsigned char fblockId;
    unsigned char instanceId;
    unsigned short functionId;
    unsigned char opType;
};

struct CHBMostErrorCounters {
    CHBMostErrorCounters();
    ~CHBMostErrorCounters();

    unsigned char version;
    unsigned counters[5];
};

class CHBNetServiceWrapper {
public:
    void readErrorCounters(unsigned char *data) __asm__("FUN_08ddecd8");
    void startLightDetection() __asm__("FUN_08dded28");
    void setTxGain(int isHigh) __asm__("FUN_08ddee90");
    void setExclusiveMessageTransmissionMode(const int &mode) __asm__("FUN_08ddf01c");
};

class CHBMostClientList {
public:
    CHBMostClientList();

private:
    int m_0[4];
};

class CHBMOSTDiagnosticsStub {
public:
    CHBMOSTDiagnosticsStub();
    virtual ~CHBMOSTDiagnosticsStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateLightNotOff(int count);
    virtual void updateCriticalUnlock(int count);
    virtual void updateSuddenLightOff(int count);
    virtual void updateShortUnlock(int count);
    virtual void updateConfigStatusTimeout(int count);
    virtual void updateUnacknowledgedMessage(const CHBUnacknowledgedMessage &message);
    virtual void vf28();
    virtual void updateNetOff(int isOff);
    virtual void vf30();
    virtual void updateUnansweredMessage(const CHBUnansweredMessage &message);
    virtual void requestSetTxGain(const int &gain);
    virtual void requestResetErrorCounters();
    virtual void requestSetExclusiveMode(const int &mode);
    virtual void vf44();
    virtual void requestErrorCounters();
    virtual void responseErrorCounters(const CHBMostErrorCounters &counters);
    virtual void vf50();
    virtual void vf54();

    const int &isNetOff() const { return m_isNetOff; }

protected:
    int m_4[37];
    int m_isNetOff;
    int m_156[14];
};

class CHBMOSTDiagnostics : public CHBMOSTDiagnosticsStub, public CHBTimerListener {
public:
    CHBMOSTDiagnostics();
    CHBMOSTDiagnostics *instance() __asm__("FUN_08dd6948") __attribute__((pure));
    void reportShortUnlockEvent() __asm__("FUN_08dd6958");
    void dumpAll() __asm__("FUN_08dd69cc");
    void reportMPRChangedDelayedEvent(int oldPosition, int newPosition) __asm__("FUN_08dd6ac4");
    void reportNetOnEvent() __asm__("FUN_08dd6bb4");
    void reportNetOffEvent() __asm__("FUN_08dd6c80");
    void reportCriticalUnlockEvent() __asm__("FUN_08dd6d48");
    void reportConfigurationStatus(int status) __asm__("FUN_08dd6e14");
    void reportDeviceNoAnswer(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                              unsigned short functionId, unsigned char opType) __asm__("FUN_08dd6f58");
    void reportNetOnTimeStatus(int info) __asm__("FUN_08dd704c");
    void requestSetTxGain(const int &gain) __asm__("FUN_08dd7104");
    void requestResetErrorCounters() __asm__("FUN_08dd715c");
    void requestErrorCounters() __asm__("FUN_08dd7260");
    void processEvent(CHBTimerEvent &event) __asm__("FUN_08dd739c");
    void requestSetExclusiveMode(const int &mode) __asm__("FUN_08dd74ec");

private:
    enum {
        UNLOCK_IDLE = 0,
        UNLOCK_NET_ON = 1,
        UNLOCK_NET_ON_STABLE = 2,
        UNLOCK_CONFIGURED = 3,
        UNLOCK_READY = 4,
        UNLOCK_DETECTED = 5,
        UNLOCK_POSITION_CHANGED = 6
    };

    int m_shortUnlocks;
    int m_criticalUnlocks;
    int m_lightNotOff;
    int m_configStatusTimeouts;
    int m_suddenLightOffs;
    CHBUnacknowledgedMessage m_unacknowledged;
    CHBUnansweredMessage m_unanswered;
    int m_unlockState;
    CHBTimer m_netOnTimer;
    CHBTimer m_shortUnlockTimer;
    CHBTimer m_lightOffTimer;
    int m_isShutdown;
    int m_hasCriticalUnlock;
    CHBTimer m_configStatusTimer;
    CHBNetServiceWrapper *m_netService;
    int m_exclusiveMode;
    CHBMostClientList m_clients;
    int m_configStatus;
};

#endif
