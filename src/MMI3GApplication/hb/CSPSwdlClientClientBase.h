#pragma interface

#include "CHBClientBase.h"

class CHBClient_086c0040;

class CSPSwdlClientClientBaseBroker {
public:
    static CSPSwdlClientClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_086bfb68");
    void detach(CHBClient_086c0040 *client) __asm__("FUN_086bfbe0");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_086bfb98");
};

class CHBClient_086c0040 {
public:
    CHBClient_086c0040();
    virtual ~CHBClient_086c0040();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPSwdlClientClientBase : public CHBClient_086c0040, public CHBListener_093d4d2c {
public:
    CSPSwdlClientClientBase(void *context);
    virtual ~CSPSwdlClientClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_086bf71e");
    virtual int vf3() __asm__("FUN_086bf6c0");
    virtual int vf4() __asm__("FUN_086bf6d4");
    virtual void notify1() __asm__("FUN_086bf6f4");
    virtual void notify2() __asm__("FUN_086bf710");

private:
    CSPSwdlClientClientBaseBroker *m_broker;
    int m_24;
};
