#pragma interface

#include "CHBClientBase.h"

class CHBClient_08721ae4;

class CSPHSwdlDeviceInfoClientBaseBroker {
public:
    static CSPHSwdlDeviceInfoClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08720c2c");
    void detach(CHBClient_08721ae4 *client) __asm__("FUN_08720ce4");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08720c74");
    void request(int id, CHBClient_08721ae4 *client) __asm__("FUN_08720cbc");
    void cancel(int id, CHBClient_08721ae4 *client) __asm__("FUN_08720cd0");
};

class CHBClient_08721ae4 {
public:
    CHBClient_08721ae4();
    virtual ~CHBClient_08721ae4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHSwdlDeviceInfoClientBase : public CHBClient_08721ae4, public CHBListener_093d4d2c {
public:
    CSPHSwdlDeviceInfoClientBase(void *context);
    virtual ~CSPHSwdlDeviceInfoClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0871f408");
    virtual int vf3() __asm__("FUN_0871f178");
    virtual int vf4() __asm__("FUN_0871f18c");
    virtual int vf5() __asm__("FUN_0871f1a0");
    virtual int vf6() __asm__("FUN_0871f1b4");
    virtual int vf7() __asm__("FUN_0871f1c8");
    virtual int vf8() __asm__("FUN_0871f1dc");
    virtual int vf9() __asm__("FUN_0871f1f0");
    virtual int vf10() __asm__("FUN_0871f204");
    virtual int vf11() __asm__("FUN_0871f218");
    virtual int vf12() __asm__("FUN_0871f22c");
    virtual int vf13() __asm__("FUN_0871f240");
    virtual int vf14() __asm__("FUN_0871f254");
    virtual int vf15() __asm__("FUN_0871f268");
    virtual int vf16() __asm__("FUN_0871f27c");
    virtual int vf17() __asm__("FUN_0871f290");
    virtual int vf18() __asm__("FUN_0871f2a4");
    virtual int vf19() __asm__("FUN_0871f2b8");
    virtual int vf20() __asm__("FUN_0871f2cc");
    virtual int vf21() __asm__("FUN_0871f2e0");
    virtual int vf22() __asm__("FUN_0871f2f4");
    virtual int vf23() __asm__("FUN_0871f308");
    virtual int vf24() __asm__("FUN_0871f31c");
    virtual int vf25() __asm__("FUN_0871f330");
    virtual int vf26() __asm__("FUN_0871f344");
    virtual int vf27() __asm__("FUN_0871f358");
    virtual int vf28() __asm__("FUN_0871f36c");
    virtual int vf29() __asm__("FUN_0871f380");
    virtual int vf30() __asm__("FUN_0871f394");
    virtual int vf31() __asm__("FUN_0871f3a8");
    virtual int vf32() __asm__("FUN_0871f3bc");
    virtual void notify1() __asm__("FUN_0871f3dc");
    virtual void notify2() __asm__("FUN_0871f3f8");

    void request(int id, bool start) __asm__("FUN_0871f130");

private:
    CSPHSwdlDeviceInfoClientBaseBroker *m_broker;
    int m_24;
};
