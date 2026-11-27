#pragma interface

#include "CHBClientBase.h"

class CHBClient_0902ce50;

class CSGErrorMemoryCtrlClientBaseBroker {
public:
    static CSGErrorMemoryCtrlClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0902c568");
    void detach(CHBClient_0902ce50 *client) __asm__("FUN_0902c5e0");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0902c598");
};

class CHBClient_0902ce50 {
public:
    CHBClient_0902ce50();
    virtual ~CHBClient_0902ce50();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGErrorMemoryCtrlClientBase : public CHBClient_0902ce50, public CHBListener_093d4d2c {
public:
    CSGErrorMemoryCtrlClientBase(void *context);
    virtual ~CSGErrorMemoryCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0902b810");
    virtual int vf3() __asm__("FUN_0902b694");
    virtual int vf4() __asm__("FUN_0902b6a8");
    virtual int vf5() __asm__("FUN_0902b6bc");
    virtual int vf6() __asm__("FUN_0902b6d0");
    virtual int vf7() __asm__("FUN_0902b6e4");
    virtual int vf8() __asm__("FUN_0902b6f8");
    virtual int vf9() __asm__("FUN_0902b70c");
    virtual int vf10() __asm__("FUN_0902b720");
    virtual int vf11() __asm__("FUN_0902b734");
    virtual int vf12() __asm__("FUN_0902b748");
    virtual int vf13() __asm__("FUN_0902b75c");
    virtual int vf14() __asm__("FUN_0902b770");
    virtual int vf15() __asm__("FUN_0902b784");
    virtual int vf16() __asm__("FUN_0902b798");
    virtual int vf17() __asm__("FUN_0902b7ac");
    virtual int vf18() __asm__("FUN_0902b7c0");
    virtual int vf19() __asm__("FUN_0902b7d4");
    virtual void notify1() __asm__("FUN_0902b7e8");
    virtual void notify2() __asm__("FUN_0902b7fc");

private:
    CSGErrorMemoryCtrlClientBaseBroker *m_broker;
    int m_24;
};
