/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fno-regmove -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
#pragma interface
#include "CHBEventHandler.h"
#include "CHBLogFuncBase.h"

enum {
    EVENT_RESULT_TIMEOUT = 8,
    EVENT_RESPONSE_TIMEOUT = 10,
    EVENT_RETRY_TIMEOUT = 24
};

void forwardEvent(CHBEventHandler *handler, const CHBLogFuncEvent *event, int status) __asm__("FUN_0808d530");

static inline int isTimeout(unsigned int type)
{
    return type - EVENT_RESULT_TIMEOUT <= EVENT_RESPONSE_TIMEOUT - EVENT_RESULT_TIMEOUT || type == EVENT_RETRY_TIMEOUT;
}

static inline int isUnreachable(int status)
{
    return status == MESSAGE_STATUS_2 || status == MESSAGE_STATUS_4 || status == MESSAGE_STATUS_3 || status == MESSAGE_STATUS_17;
}

static inline int deviceOf(const CHBLogFuncEvent *event)
{
    return event->m_device;
}

static inline int functionOf(const CHBLogFuncEvent *event)
{
    return event->m_functionId;
}

void forwardEvent(CHBEventHandler *handler, const CHBLogFuncEvent *event, int status)
{
    if (isTimeout(event->m_type))
        handler->onRequestFailed(event, status);
    else if (isUnreachable(status))
        handler->onUnreachable(deviceOf(event), functionOf(event), status);
}
