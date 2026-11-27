#pragma interface

#include "CHBClientBase.h"

class CHBClient_08451b44;

class CGDTCPClientBaseBroker {
public:
    static CGDTCPClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08451198");
    void detach(CHBClient_08451b44 *client) __asm__("FUN_08451228");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_084511e0");
};

class CHBClient_08451b44 {
public:
    CHBClient_08451b44();
    virtual ~CHBClient_08451b44();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CGDTCPClientBase : public CHBClient_08451b44, public CHBListener_093d4d2c {
public:
    CGDTCPClientBase(void *context);
    virtual ~CGDTCPClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0844fc24");
    virtual int vf3() __asm__("FUN_0844faac");
    virtual int vf4() __asm__("FUN_0844fac0");
    virtual int vf5() __asm__("FUN_0844fad4");
    virtual int vf6() __asm__("FUN_0844fae8");
    virtual int vf7() __asm__("FUN_0844fafc");
    virtual int vf8() __asm__("FUN_0844fb10");
    virtual int vf9() __asm__("FUN_0844fb24");
    virtual int vf10() __asm__("FUN_0844fb38");
    virtual int vf11() __asm__("FUN_0844fb50");
    virtual int vf12() __asm__("FUN_0844fb64");
    virtual int vf13() __asm__("FUN_0844fb7c");
    virtual int vf14() __asm__("FUN_0844fb94");
    virtual int vf15() __asm__("FUN_0844fbac");
    virtual int vf16() __asm__("FUN_0844fbc4");
    virtual int vf17() __asm__("FUN_0844fbd8");
    virtual void notify1() __asm__("FUN_0844fbf8");
    virtual void notify2() __asm__("FUN_0844fc14");

private:
    CGDTCPClientBaseBroker *m_broker;
    int m_24;
};
