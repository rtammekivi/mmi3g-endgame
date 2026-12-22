#ifndef CASWDLPROCESSCONTROLEVENTS_H
#define CASWDLPROCESSCONTROLEVENTS_H

#pragma interface

class CASWDLControlEventData {
public:
    int m_0;
    int m_type;
    int m_value;
    int m_receiver;
    int m_request;
};

class CASWDLControlEvent {
public:
    char m_0[20];
    CASWDLControlEventData m_data;
};

class CASWDLEventProcessor {
public:
    CASWDLEventProcessor();
    virtual ~CASWDLEventProcessor();
    virtual void onEvent(CASWDLControlEvent *event) = 0;
};

class CASWDLEventClient {
public:
    CASWDLEventClient();
    virtual ~CASWDLEventClient();
    virtual void onClientEvent(CASWDLControlEvent *event) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CASWDLMmiControlHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void setActive(bool active);
    virtual void reset();
};

class CASWDLProcessMmiControlEvent : public CASWDLEventProcessor, public CASWDLEventClient {
public:
    virtual ~CASWDLProcessMmiControlEvent();
    virtual void onEvent(CASWDLControlEvent *event) __asm__("FUN_086a3df8");

private:
    CASWDLMmiControlHandler *m_handler;
};

class CASWDLDownloadControlHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void onRequest(int request);
    virtual void onDeviceRemoved();
    virtual void onMediaInserted();
    virtual void onMediaRemoved();
    virtual void onStart(int request);
    virtual void onStopped();
    virtual void onAccepted();
    virtual void onRejected(int request);
    virtual void setMode(int mode, int request);
    virtual void setEnabled(int enabled);
    virtual void onSelected(int index);
    virtual void onDeclined();
    virtual void onFinished(int failed);
    virtual void acknowledge(int request);
    virtual void onRestart();
    virtual void onProgress(int value);
    virtual void onState(int value);
    virtual void onSuspend();
    virtual void onResume();
    virtual void onShutdown();
    virtual void onWakeup();
    virtual void onReset();
};

class CASWDLProcessDownloadControlEvent : public CASWDLEventProcessor, public CASWDLEventClient {
public:
    virtual ~CASWDLProcessDownloadControlEvent();
    virtual void onEvent(CASWDLControlEvent *event) __asm__("FUN_086a3f94");

private:
    CASWDLDownloadControlHandler *m_handler;
};

class CASWDLDeviceControlHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void onAvailable(int device);
    virtual void onUnavailable(int device);
    virtual void onActivated(int device);
    virtual void onDeactivated(int device);
};

class CASWDLProcessDeviceControlEvent : public CASWDLEventProcessor, public CASWDLEventClient {
public:
    virtual ~CASWDLProcessDeviceControlEvent();
    virtual void onEvent(CASWDLControlEvent *event) __asm__("FUN_086a4344");

private:
    CASWDLDeviceControlHandler *m_handler;
};

#endif
