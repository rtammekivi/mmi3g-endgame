/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CHBRequestProxy.h"

enum {
    REQUEST_KIND = 3,
    RESPONSE_EVENT = 0x80000005
};

class CTrackedProxy : public CHBRequestProxy {
public:
    int request(const void *owner) __asm__("FUN_091cfdb8");
    CHBRequestMessage *newMessage(int kind) __asm__("FUN_091cfcfc");
};

int CTrackedProxy::request(const void *owner)
{
    attach(RESPONSE_EVENT, ++m_sequence, owner);
    CHBRequestMessage *message = newMessage(REQUEST_KIND);
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}
