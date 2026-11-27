#pragma interface

#include "CHBClientBase.h"

class CHBClient_08dd412c;

class CSGMostSubsystemClientBaseBroker {
public:
    static CSGMostSubsystemClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08dd3bc8");
    void detach(CHBClient_08dd412c *client) __asm__("FUN_08dd3c68");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08dd3bf8");
    void request(int id, CHBClient_08dd412c *client) __asm__("FUN_08dd3c40");
    void cancel(int id, CHBClient_08dd412c *client) __asm__("FUN_08dd3c54");
};

class CHBClient_08dd412c {
public:
    CHBClient_08dd412c();
    virtual ~CHBClient_08dd412c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGMostSubsystemClientBase : public CHBClient_08dd412c, public CHBListener_093d4d2c {
public:
    CSGMostSubsystemClientBase(void *context);
    virtual ~CSGMostSubsystemClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08dd36d4");
    virtual int vf3() __asm__("FUN_08dd3674");
    virtual int vf4() __asm__("FUN_08dd3688");
    virtual void notify1() __asm__("FUN_08dd36a8");
    virtual void notify2() __asm__("FUN_08dd36c4");

    void request(int id, bool start) __asm__("FUN_08dd362c");

private:
    CSGMostSubsystemClientBaseBroker *m_broker;
    int m_24;
};
