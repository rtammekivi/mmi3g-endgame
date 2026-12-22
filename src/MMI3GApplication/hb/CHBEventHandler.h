#ifndef CHBEVENTHANDLER_H
#define CHBEVENTHANDLER_H

#pragma interface

#include "CHBMOSTMessage.h"

class CHBLogFuncEvent;

class CHBEventHandler {
public:
    virtual ~CHBEventHandler();
    virtual void onError(unsigned short fblockKey, unsigned short functionId, unsigned char error, CHBMOSTStream &data);
    virtual void onSenderError(unsigned short fblockKey, unsigned short functionId, unsigned short sender, unsigned char error,
                               CHBMOSTStream &data);
    virtual void onRequestFailed(const CHBLogFuncEvent *event, int status);
    virtual void onUnreachable(unsigned short fblockKey, unsigned short functionId, int status);
};

class CHBEventHandlerList {
public:
    int count() const { return m_count; }
    CHBEventHandler *&at(int index) __asm__("FUN_0805f3e4");

private:
    int m_count;
};

void hbDispatchMOSTError(CHBEventHandler *handler, const CHBMOSTMessage &message) __asm__("FUN_0808d3c8");

#endif
