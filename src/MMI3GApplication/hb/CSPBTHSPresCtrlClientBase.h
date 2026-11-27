#pragma interface

#include "CHBClientBase.h"

class CHBClient_091b6150;

class CSPBTHSPresCtrlClientBaseBroker {
public:
    static CSPBTHSPresCtrlClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091b5b74");
    void detach(CHBClient_091b6150 *client) __asm__("FUN_091b5c14");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091b5ba4");
    void request(int id, CHBClient_091b6150 *client) __asm__("FUN_091b5bec");
    void cancel(int id, CHBClient_091b6150 *client) __asm__("FUN_091b5c00");
};

class CHBClient_091b6150 {
public:
    CHBClient_091b6150();
    virtual ~CHBClient_091b6150();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPBTHSPresCtrlClientBase : public CHBClient_091b6150, public CHBListener_093d4d2c {
public:
    CSPBTHSPresCtrlClientBase(void *context);
    virtual ~CSPBTHSPresCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091b53cc");
    virtual int vf3() __asm__("FUN_091b5330");
    virtual int vf4() __asm__("FUN_091b5344");
    virtual int vf5() __asm__("FUN_091b5358");
    virtual int vf6() __asm__("FUN_091b536c");
    virtual int vf7() __asm__("FUN_091b5380");
    virtual void notify1() __asm__("FUN_091b53a0");
    virtual void notify2() __asm__("FUN_091b53bc");

    void request(int id, bool start) __asm__("FUN_091b52e8");

private:
    CSPBTHSPresCtrlClientBaseBroker *m_broker;
    int m_24;
};
