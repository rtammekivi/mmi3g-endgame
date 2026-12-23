#ifndef CHBMOSTOVERIPEVENT_H
#define CHBMOSTOVERIPEVENT_H

#pragma interface

#include "CHBNetServiceWrapperEvents.h"

struct CMoipRegistration {
    int action;
    int kind;
    unsigned char fblockId;
    unsigned char instanceId;
};

struct CMoipDeviceId {
    unsigned short deviceId;
};

struct CMoipNetworkState {
    int status;
};

struct CMoipShutdownState {
    int state;
    int result;
};

struct CMoipSyncChannel {
    CMoipSyncChannel() : count(0), error(0) {}

    int action;
    unsigned char fblockId;
    unsigned char instanceId;
    unsigned char count;
    unsigned char error;
};

struct CMoipVersion {
    unsigned short major;
    unsigned short minor;
};

class CHBMostOverIPEvent {
public:
    enum EType { REGISTRATION = 1, MOST_MESSAGE, NETWORK_STATUS, DEVICE_ID };

    CHBMostOverIPEvent(const CMoipRegistration &registration);
    CHBMostOverIPEvent(const CHBMostOutMessage &message);
    CHBMostOverIPEvent(const CMoipDeviceId &deviceId);
    CHBMostOverIPEvent(const CMoipSyncChannel &channel, const CHBMessageStream &channels);
    CHBMostOverIPEvent(const CMoipVersion &version);
    CHBMostOverIPEvent(const CMoipNetworkState &state);
    CHBMostOverIPEvent(const CMoipShutdownState &state);
    ~CHBMostOverIPEvent();

    void set(const CMoipRegistration &registration) __asm__("FUN_08df5a70");
    void set(const CMoipDeviceId &deviceId) __asm__("FUN_08df596c");
    void send() const __asm__("FUN_081867d4");

private:
    int m_type;
    union {
        CMoipRegistration m_registration;
        CMoipDeviceId m_deviceId;
        CMoipNetworkState m_networkState;
        CMoipShutdownState m_shutdownState;
    };
    CHBMostOutMessage m_message;
    CHBMessageStream m_channels;
};

#endif
