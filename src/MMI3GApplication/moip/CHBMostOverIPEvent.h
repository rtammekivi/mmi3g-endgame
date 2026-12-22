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

class CHBMostOverIPEvent {
public:
    enum EType { REGISTRATION = 1, MOST_MESSAGE, NETWORK_STATUS, DEVICE_ID };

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
