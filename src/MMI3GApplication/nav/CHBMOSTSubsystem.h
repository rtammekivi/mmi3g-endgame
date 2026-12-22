#ifndef CHBMOSTSUBSYSTEM_H
#define CHBMOSTSUBSYSTEM_H

#pragma interface

#include "CHBList.h"
#include "CHBLogFuncBase.h"
#include "CHBString.h"

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(CHBTimerEvent &event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void start(int ms, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    static int matches(int timerId, CHBTimer *timer) __asm__("FUN_080949b0");
    int matches(int timerId) const __asm__("FUN_080949b0");
    int isActive() const { return m_id != 0; }
    void cancel()
    {
        if (isActive())
            stop();
    }

private:
    int m_0[3];
    int m_id;
};

const unsigned char *streamBytes(const CHBMessageStream *stream) __asm__("FUN_0807d964");

struct CHBMostChipMessage {
    unsigned short deviceId() const { return address[1] | address[0] << 8; }
    unsigned char instance() const { return instanceId; }
    const unsigned char &position() const { return instanceId; }
    unsigned short fblockKey() const { return instanceId | fblockId << 8; }
    unsigned short functionId() const { return function[1] | function[0] << 8; }
    unsigned short dataLength() const { return length[1] | length[0] << 8; }

    int isStatus() const;

    unsigned char address[2];
    unsigned char fblockId;
    unsigned char instanceId;
    unsigned char function[2];
    unsigned char opType;
    unsigned char length[2];
    CHBMessageStream data;
    int senderHandle;
    int status;
};

struct CHBMostChipEvent {
    int m_0[5];
    unsigned char type;
    CHBMessageStream data;
};

#endif
