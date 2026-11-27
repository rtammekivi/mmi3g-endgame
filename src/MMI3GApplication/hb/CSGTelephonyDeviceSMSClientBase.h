#pragma interface

#include "CHBClientBase.h"

class CHBClient_08fe0a38;

class CSGTelephonyDeviceSMSClientBaseBroker {
public:
    static CSGTelephonyDeviceSMSClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08fdfce0");
    void detach(CHBClient_08fe0a38 *client) __asm__("FUN_08fdfd80");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08fdfd10");
    void request(int id, CHBClient_08fe0a38 *client) __asm__("FUN_08fdfd58");
    void cancel(int id, CHBClient_08fe0a38 *client) __asm__("FUN_08fdfd6c");
};

class CHBClient_08fe0a38 {
public:
    CHBClient_08fe0a38();
    virtual ~CHBClient_08fe0a38();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGTelephonyDeviceSMSClientBase : public CHBClient_08fe0a38, public CHBListener_093d4d2c {
public:
    CSGTelephonyDeviceSMSClientBase(void *context);
    virtual ~CSGTelephonyDeviceSMSClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fdf78c");
    virtual int vf3() __asm__("FUN_08fdf4c0");
    virtual int vf4() __asm__("FUN_08fdf4d4");
    virtual int vf5() __asm__("FUN_08fdf4e8");
    virtual int vf6() __asm__("FUN_08fdf4fc");
    virtual int vf7() __asm__("FUN_08fdf510");
    virtual int vf8() __asm__("FUN_08fdf524");
    virtual int vf9() __asm__("FUN_08fdf538");
    virtual int vf10() __asm__("FUN_08fdf54c");
    virtual int vf11() __asm__("FUN_08fdf560");
    virtual int vf12() __asm__("FUN_08fdf574");
    virtual int vf13() __asm__("FUN_08fdf588");
    virtual int vf14() __asm__("FUN_08fdf59c");
    virtual int vf15() __asm__("FUN_08fdf5b0");
    virtual int vf16() __asm__("FUN_08fdf5c4");
    virtual int vf17() __asm__("FUN_08fdf5d8");
    virtual int vf18() __asm__("FUN_08fdf5ec");
    virtual int vf19() __asm__("FUN_08fdf600");
    virtual int vf20() __asm__("FUN_08fdf614");
    virtual int vf21() __asm__("FUN_08fdf628");
    virtual int vf22() __asm__("FUN_08fdf63c");
    virtual int vf23() __asm__("FUN_08fdf650");
    virtual int vf24() __asm__("FUN_08fdf664");
    virtual int vf25() __asm__("FUN_08fdf678");
    virtual int vf26() __asm__("FUN_08fdf68c");
    virtual int vf27() __asm__("FUN_08fdf6a0");
    virtual int vf28() __asm__("FUN_08fdf6b4");
    virtual int vf29() __asm__("FUN_08fdf6c8");
    virtual int vf30() __asm__("FUN_08fdf6dc");
    virtual int vf31() __asm__("FUN_08fdf6f0");
    virtual int vf32() __asm__("FUN_08fdf704");
    virtual int vf33() __asm__("FUN_08fdf718");
    virtual int vf34() __asm__("FUN_08fdf72c");
    virtual int vf35() __asm__("FUN_08fdf740");
    virtual void notify1() __asm__("FUN_08fdf760");
    virtual void notify2() __asm__("FUN_08fdf77c");

    void request(int id, bool start) __asm__("FUN_08fdf478");

private:
    CSGTelephonyDeviceSMSClientBaseBroker *m_broker;
    int m_24;
};
