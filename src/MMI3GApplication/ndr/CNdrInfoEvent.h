#ifndef CNDRINFOEVENT_H
#define CNDRINFOEVENT_H

#pragma interface

#include "CNdrMessage.h"

enum ENdrInfo { NDR_RESTARTED = 0, NDR_MESSAGE = 2, NDR_CLOSED = 3 };

class CNdrInfoEvent {
public:
    CNdrInfoEvent(int info, int reason);
    CNdrInfoEvent(const CNdrInfoEvent &event);
    virtual ~CNdrInfoEvent();
    int info() const __asm__("FUN_08542d00");
    CNdrMessage message() const __asm__("FUN_08542d28");
    void setMessage(const CNdrMessage &message) __asm__("FUN_08542d10");
    void send() __asm__("FUN_08542f74");

private:
    int m_info;
    CNdrMessage m_message;
};

#endif
