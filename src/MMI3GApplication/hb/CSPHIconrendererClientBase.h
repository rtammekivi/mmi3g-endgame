#pragma interface

#include "CHBClientBase.h"

class CHBClient_0905f48c;

class CSPHIconrendererClientBaseBroker {
public:
    static CSPHIconrendererClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0905ed28");
    void detach(CHBClient_0905f48c *client) __asm__("FUN_0905ede0");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0905ed70");
};

class CHBClient_0905f48c {
public:
    CHBClient_0905f48c();
    virtual ~CHBClient_0905f48c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHIconrendererClientBase : public CHBClient_0905f48c, public CHBListener_093d4d2c {
public:
    CSPHIconrendererClientBase(void *context);
    virtual ~CSPHIconrendererClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0905e48c");
    virtual int vf3() __asm__("FUN_0905e3c8");
    virtual int vf4() __asm__("FUN_0905e3dc");
    virtual int vf5() __asm__("FUN_0905e3f0");
    virtual int vf6() __asm__("FUN_0905e404");
    virtual int vf7() __asm__("FUN_0905e418");
    virtual int vf8() __asm__("FUN_0905e42c");
    virtual int vf9() __asm__("FUN_0905e440");
    virtual void notify1() __asm__("FUN_0905e460");
    virtual void notify2() __asm__("FUN_0905e47c");

private:
    CSPHIconrendererClientBaseBroker *m_broker;
    int m_24;
};
