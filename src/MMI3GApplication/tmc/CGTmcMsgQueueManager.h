#ifndef CGTMCMSGQUEUEMANAGER_H
#define CGTMCMSGQUEUEMANAGER_H

#pragma interface

#include "CGTmcShmDevCtrl.h"
#include "CTmcDataFSM.h"

class CHBEventReceiver {
public:
    CHBEventReceiver();
    virtual ~CHBEventReceiver();

private:
    int m_4[3];
};

class CTmcMsgReceiver : public CHBEventReceiver {
public:
    CTmcMsgReceiver();
    virtual ~CTmcMsgReceiver();
    virtual void onMessage();
    static void attach(CTmcMsgReceiver *receiver) __asm__("FUN_080e9990");
    static void detach(CTmcMsgReceiver *receiver) __asm__("FUN_080e99ac");
};

class CHBTimerEvent;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(CHBTimerEvent *event) = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

class CTmcMsgQueue {
public:
    typedef void (*Callback)(CTmcMsgQueue *queue, int event, int error);

    static CTmcMsgQueue *incoming() __asm__("FUN_081fc170");
    static CTmcMsgQueue *outgoing() __asm__("FUN_081fc15c");
    static int isValid(const CTmcMsgQueue *queue) __asm__("FUN_081fb76e");
    int put(const void *message, int size) __asm__("FUN_081fc020");
    void setCallback(Callback callback) { m_callback = callback; }

private:
    int m_0[2];
    Callback m_callback;
};

struct CTmcMsg;
struct CTmcMsgStream;

class CGTmcMsgQueueManager : public CGTmcComponent, public CTmcMsgReceiver, public CHBTimerListener {
public:
    CGTmcMsgQueueManager();
    virtual ~CGTmcMsgQueueManager();
    virtual void onMessage();
    virtual void onTimer(CHBTimerEvent *event) __asm__("FUN_080ea9f4");
    int initialize(CTmcDataFSM *fsm) __asm__("FUN_080eaaac");
    void requestContinue() __asm__("FUN_080e9bb4");
    void requestStop() __asm__("FUN_080e9c1c");
    int requestDetails(const int &msgId, const int &details, int &jobId) __asm__("FUN_080e9b00");
    void selectTmcSources(const int &tmcSources) __asm__("FUN_080e9b64");
    int setTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080ea038");

private:
    CGTmcMsgQueueManager *self() __asm__("FUN_080e9980") __attribute__((const));
    int pendingMsgs() __asm__("FUN_080e99c8");
    const CTmcMsg *nextMsg() __asm__("FUN_080e9a08");
    int releaseMsg() __asm__("FUN_080e9a28");
    int send(int type, int jobId, const void *data, int size) __asm__("FUN_080e9a40");
    void readUpdates(const CTmcMsgStream *stream, CTmcStorageIdUpdates &updates) __asm__("FUN_080e9c84");
    void readNewMsgs() __asm__("FUN_080ea148");

    int m_jobId;
    CTmcDataFSM *m_fsm;
    CTmcMsgQueue *m_incoming;
    CTmcMsgQueue *m_outgoing;
    CHBTimer m_timer;
};

#endif
