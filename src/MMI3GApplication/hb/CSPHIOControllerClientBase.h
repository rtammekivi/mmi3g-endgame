#pragma interface

#include "CHBClientBase.h"

class CHBClient_09181a90;

class CSPHIOControllerClientBaseBroker {
public:
    static CSPHIOControllerClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091813a8");
    void detach(CHBClient_09181a90 *client) __asm__("FUN_09181448");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091813d8");
    void request(int id, CHBClient_09181a90 *client) __asm__("FUN_09181420");
    void cancel(int id, CHBClient_09181a90 *client) __asm__("FUN_09181434");
};

class CHBClient_09181a90 {
public:
    CHBClient_09181a90();
    virtual ~CHBClient_09181a90();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHIOControllerClientBase : public CHBClient_09181a90, public CHBListener_093d4d2c {
public:
    CSPHIOControllerClientBase(void *context);
    virtual ~CSPHIOControllerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09180bc4");
    virtual int vf3() __asm__("FUN_09180b3c");
    virtual int vf4() __asm__("FUN_09180b50");
    virtual int vf5() __asm__("FUN_09180b64");
    virtual int vf6() __asm__("FUN_09180b78");
    virtual void notify1() __asm__("FUN_09180b98");
    virtual void notify2() __asm__("FUN_09180bb4");

    void request(int id, bool start) __asm__("FUN_09180af4");

private:
    CSPHIOControllerClientBaseBroker *m_broker;
    int m_24;
};
