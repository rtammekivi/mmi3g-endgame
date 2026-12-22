#ifndef CHBMOSTCONTROLPROXY_H
#define CHBMOSTCONTROLPROXY_H

#pragma interface

#include "CHBProxy.h"

struct CHBMOSTControlReply {
    int m_state;
    int m_result;
};

class CHBMOSTControlNotification : public CHBProxyMessage {
public:
    const int &result() const { return m_body.m_result; }

    union {
        unsigned char m_available;
        struct {
            int m_0;
            int m_networkState;
            int m_result;
        } m_body;
    };
};

class CHBMOSTControlProxy : public CHBProxy {
public:
    void handleMessage(const CHBMOSTControlNotification &message) __asm__("FUN_08088904");

private:
    unsigned char m_available;
    int m_networkState;
    char m_108[12];
    int m_result;
};

extern CHBProxyRequestMap mostControlReplies __asm__("d_09a6b6b8");

#endif
