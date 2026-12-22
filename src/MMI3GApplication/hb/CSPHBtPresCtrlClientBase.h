#pragma interface

#include "CHBClientBase.h"

class CHBClient_0913a1e8;

class CSPHBtPresCtrlClientBaseBroker {
public:
    static CSPHBtPresCtrlClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_09139784");
    void detach(CHBClient_0913a1e8 *client) __asm__("FUN_09139840");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091397e4");
};

class CHBClient_0913a1e8 {
public:
    CHBClient_0913a1e8();
    virtual ~CHBClient_0913a1e8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHBtPresCtrlClientBase : public CHBClient_0913a1e8, public CHBListener_093d4d2c {
public:
    CSPHBtPresCtrlClientBase(void *context);
    virtual ~CSPHBtPresCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09138650");
    virtual int vf3() __asm__("FUN_0913844c");
    virtual int vf4() __asm__("FUN_09138460");
    virtual int vf5() __asm__("FUN_09138474");
    virtual int vf6() __asm__("FUN_09138488");
    virtual int vf7() __asm__("FUN_0913849c");
    virtual int vf8() __asm__("FUN_091384b0");
    virtual int vf9() __asm__("FUN_091384c4");
    virtual int vf10() __asm__("FUN_091384d8");
    virtual int vf11() __asm__("FUN_091384ec");
    virtual int vf12() __asm__("FUN_09138500");
    virtual int vf13() __asm__("FUN_09138514");
    virtual int vf14() __asm__("FUN_09138528");
    virtual int vf15() __asm__("FUN_0913853c");
    virtual int vf16() __asm__("FUN_09138550");
    virtual int vf17() __asm__("FUN_09138564");
    virtual int vf18() __asm__("FUN_09138578");
    virtual int vf19() __asm__("FUN_0913858c");
    virtual int vf20() __asm__("FUN_091385a0");
    virtual int vf21() __asm__("FUN_091385b4");
    virtual int vf22() __asm__("FUN_091385c8");
    virtual int vf23() __asm__("FUN_091385dc");
    virtual int vf24() __asm__("FUN_091385f0");
    virtual int vf25() __asm__("FUN_09138604");
    virtual void notify1() __asm__("FUN_09138624");
    virtual void notify2() __asm__("FUN_09138640");

    int requestDisconnectService(const int &service) __asm__("FUN_088abd90");

private:
    CSPHBtPresCtrlClientBaseBroker *m_broker;
    int m_24;
};
