#pragma interface

#include "CHBClientBase.h"

class CHBClient_091a8db4;

class CSPHSMSClientBaseBroker {
public:
    static CSPHSMSClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091a80d8");
    void detach(CHBClient_091a8db4 *client) __asm__("FUN_091a8190");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091a8120");
    void request(int id, CHBClient_091a8db4 *client) __asm__("FUN_091a8168");
    void cancel(int id, CHBClient_091a8db4 *client) __asm__("FUN_091a817c");
};

class CHBClient_091a8db4 {
public:
    CHBClient_091a8db4();
    virtual ~CHBClient_091a8db4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHSMSClientBase : public CHBClient_091a8db4, public CHBListener_093d4d2c {
public:
    CSPHSMSClientBase(void *context);
    virtual ~CSPHSMSClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091a6724");
    virtual int vf3() __asm__("FUN_091a6494");
    virtual int vf4() __asm__("FUN_091a64a8");
    virtual int vf5() __asm__("FUN_091a64bc");
    virtual int vf6() __asm__("FUN_091a64d0");
    virtual int vf7() __asm__("FUN_091a64e4");
    virtual int vf8() __asm__("FUN_091a64f8");
    virtual int vf9() __asm__("FUN_091a650c");
    virtual int vf10() __asm__("FUN_091a6520");
    virtual int vf11() __asm__("FUN_091a6534");
    virtual int vf12() __asm__("FUN_091a6548");
    virtual int vf13() __asm__("FUN_091a655c");
    virtual int vf14() __asm__("FUN_091a6570");
    virtual int vf15() __asm__("FUN_091a6584");
    virtual int vf16() __asm__("FUN_091a6598");
    virtual int vf17() __asm__("FUN_091a65ac");
    virtual int vf18() __asm__("FUN_091a65c0");
    virtual int vf19() __asm__("FUN_091a65d4");
    virtual int vf20() __asm__("FUN_091a65e8");
    virtual int vf21() __asm__("FUN_091a65fc");
    virtual int vf22() __asm__("FUN_091a6610");
    virtual int vf23() __asm__("FUN_091a6624");
    virtual int vf24() __asm__("FUN_091a6638");
    virtual int vf25() __asm__("FUN_091a664c");
    virtual int vf26() __asm__("FUN_091a6660");
    virtual int vf27() __asm__("FUN_091a6674");
    virtual int vf28() __asm__("FUN_091a6688");
    virtual int vf29() __asm__("FUN_091a669c");
    virtual int vf30() __asm__("FUN_091a66b0");
    virtual int vf31() __asm__("FUN_091a66c4");
    virtual int vf32() __asm__("FUN_091a66d8");
    virtual void notify1() __asm__("FUN_091a66f8");
    virtual void notify2() __asm__("FUN_091a6714");

    void request(int id, bool start) __asm__("FUN_091a644c");

private:
    CSPHSMSClientBaseBroker *m_broker;
    int m_24;
};
