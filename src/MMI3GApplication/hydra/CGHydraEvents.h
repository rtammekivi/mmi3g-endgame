#ifndef CGHYDRAEVENTS_H
#define CGHYDRAEVENTS_H

#pragma interface

class CGHydraServer;
class CGTask;

template <class T> struct CGEvent {
    int m_0[5];
    T m_data;
};

class CGResourceEventReceiverBase {
public:
    CGResourceEventReceiverBase();
    virtual ~CGResourceEventReceiverBase();

    int m_4[3];
};

class CGResourceEventReceiver : public CGResourceEventReceiverBase {
public:
    CGResourceEventReceiver();
    virtual ~CGResourceEventReceiver();
    virtual void processEvent(CGEvent<CGHydraServer *> *event) __asm__("FUN_080b3dec");
};

class CGLayerEventReceiverBase {
public:
    CGLayerEventReceiverBase();
    virtual ~CGLayerEventReceiverBase();

    int m_4[3];
};

class CGLayerEventReceiver : public CGLayerEventReceiverBase {
public:
    CGLayerEventReceiver();
    virtual ~CGLayerEventReceiver();
    virtual void processEvent(CGEvent<CGHydraServer *> *event) __asm__("FUN_080b5014");
};

struct CGResourceEvent {
    CGResourceEvent(CGHydraServer *server);
    ~CGResourceEvent();
    void send() __asm__("FUN_080b0ec0");

    CGHydraServer *m_server;
};

struct CGLayerEvent {
    CGLayerEvent(CGHydraServer *server);
    ~CGLayerEvent();
    void send() __asm__("FUN_080b0fb0");

    CGHydraServer *m_server;
};

#endif
