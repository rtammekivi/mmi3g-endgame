#pragma interface

#include "CHBClientBase.h"

class CHBClient_08724620;

class CSPHSwdlLoggingClientBaseBroker {
public:
    static CSPHSwdlLoggingClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08723b74");
    void detach(CHBClient_08724620 *client) __asm__("FUN_08723c2c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08723bbc");
};

class CHBClient_08724620 {
public:
    CHBClient_08724620();
    virtual ~CHBClient_08724620();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHSwdlLoggingClientBase : public CHBClient_08724620, public CHBListener_093d4d2c {
public:
    CSPHSwdlLoggingClientBase(void *context);
    virtual ~CSPHSwdlLoggingClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08722cc8");
    virtual int vf3() __asm__("FUN_08722b98");
    virtual int vf4() __asm__("FUN_08722bac");
    virtual int vf5() __asm__("FUN_08722bc0");
    virtual int vf6() __asm__("FUN_08722bd4");
    virtual int vf7() __asm__("FUN_08722be8");
    virtual int vf8() __asm__("FUN_08722bfc");
    virtual int vf9() __asm__("FUN_08722c10");
    virtual int vf10() __asm__("FUN_08722c28");
    virtual int vf11() __asm__("FUN_08722c3c");
    virtual int vf12() __asm__("FUN_08722c50");
    virtual int vf13() __asm__("FUN_08722c64");
    virtual int vf14() __asm__("FUN_08722c7c");
    virtual void notify1() __asm__("FUN_08722c9c");
    virtual void notify2() __asm__("FUN_08722cb8");

private:
    CSPHSwdlLoggingClientBaseBroker *m_broker;
    int m_24;
};
