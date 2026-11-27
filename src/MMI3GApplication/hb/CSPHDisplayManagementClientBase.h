#pragma interface

#include "CHBClientBase.h"

class CHBClient_0917c008;

class CSPHDisplayManagementClientBaseBroker {
public:
    static CSPHDisplayManagementClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0917b3b8");
    void detach(CHBClient_0917c008 *client) __asm__("FUN_0917b470");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0917b400");
};

class CHBClient_0917c008 {
public:
    CHBClient_0917c008();
    virtual ~CHBClient_0917c008();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHDisplayManagementClientBase : public CHBClient_0917c008, public CHBListener_093d4d2c {
public:
    CSPHDisplayManagementClientBase(void *context);
    virtual ~CSPHDisplayManagementClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0917a12c");
    virtual int vf3() __asm__("FUN_09179e9c");
    virtual int vf4() __asm__("FUN_09179eb0");
    virtual int vf5() __asm__("FUN_09179ec4");
    virtual int vf6() __asm__("FUN_09179ed8");
    virtual int vf7() __asm__("FUN_09179eec");
    virtual int vf8() __asm__("FUN_09179f00");
    virtual int vf9() __asm__("FUN_09179f14");
    virtual int vf10() __asm__("FUN_09179f28");
    virtual int vf11() __asm__("FUN_09179f3c");
    virtual int vf12() __asm__("FUN_09179f50");
    virtual int vf13() __asm__("FUN_09179f64");
    virtual int vf14() __asm__("FUN_09179f78");
    virtual int vf15() __asm__("FUN_09179f8c");
    virtual int vf16() __asm__("FUN_09179fa0");
    virtual int vf17() __asm__("FUN_09179fb4");
    virtual int vf18() __asm__("FUN_09179fc8");
    virtual int vf19() __asm__("FUN_09179fdc");
    virtual int vf20() __asm__("FUN_09179ff0");
    virtual int vf21() __asm__("FUN_0917a004");
    virtual int vf22() __asm__("FUN_0917a018");
    virtual int vf23() __asm__("FUN_0917a02c");
    virtual int vf24() __asm__("FUN_0917a040");
    virtual int vf25() __asm__("FUN_0917a054");
    virtual int vf26() __asm__("FUN_0917a068");
    virtual int vf27() __asm__("FUN_0917a07c");
    virtual int vf28() __asm__("FUN_0917a090");
    virtual int vf29() __asm__("FUN_0917a0a4");
    virtual int vf30() __asm__("FUN_0917a0b8");
    virtual int vf31() __asm__("FUN_0917a0cc");
    virtual int vf32() __asm__("FUN_0917a0e0");
    virtual void notify1() __asm__("FUN_0917a100");
    virtual void notify2() __asm__("FUN_0917a11c");

private:
    CSPHDisplayManagementClientBaseBroker *m_broker;
    int m_24;
};
