#pragma interface

#include "CHBClientBase.h"

class CHBClient_08dd320c;

class CSGRouteTreeExtensionClientBaseBroker {
public:
    static CSGRouteTreeExtensionClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08dd27bc");
    void detach(CHBClient_08dd320c *client) __asm__("FUN_08dd285c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08dd27ec");
    void request(int id, CHBClient_08dd320c *client) __asm__("FUN_08dd2834");
    void cancel(int id, CHBClient_08dd320c *client) __asm__("FUN_08dd2848");
};

class CHBClient_08dd320c {
public:
    CHBClient_08dd320c();
    virtual ~CHBClient_08dd320c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGRouteTreeExtensionClientBase : public CHBClient_08dd320c, public CHBListener_093d4d2c {
public:
    CSGRouteTreeExtensionClientBase(void *context);
    virtual ~CSGRouteTreeExtensionClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08dd2454");
    virtual int vf3() __asm__("FUN_08dd2214");
    virtual int vf4() __asm__("FUN_08dd2228");
    virtual int vf5() __asm__("FUN_08dd223c");
    virtual int vf6() __asm__("FUN_08dd2250");
    virtual int vf7() __asm__("FUN_08dd2264");
    virtual int vf8() __asm__("FUN_08dd2278");
    virtual int vf9() __asm__("FUN_08dd228c");
    virtual int vf10() __asm__("FUN_08dd22a0");
    virtual int vf11() __asm__("FUN_08dd22b4");
    virtual int vf12() __asm__("FUN_08dd22c8");
    virtual int vf13() __asm__("FUN_08dd22dc");
    virtual int vf14() __asm__("FUN_08dd22f0");
    virtual int vf15() __asm__("FUN_08dd2304");
    virtual int vf16() __asm__("FUN_08dd2318");
    virtual int vf17() __asm__("FUN_08dd232c");
    virtual int vf18() __asm__("FUN_08dd2340");
    virtual int vf19() __asm__("FUN_08dd2354");
    virtual int vf20() __asm__("FUN_08dd2368");
    virtual int vf21() __asm__("FUN_08dd237c");
    virtual int vf22() __asm__("FUN_08dd2390");
    virtual int vf23() __asm__("FUN_08dd23a4");
    virtual int vf24() __asm__("FUN_08dd23b8");
    virtual int vf25() __asm__("FUN_08dd23cc");
    virtual int vf26() __asm__("FUN_08dd23e0");
    virtual int vf27() __asm__("FUN_08dd23f4");
    virtual int vf28() __asm__("FUN_08dd2408");
    virtual void notify1() __asm__("FUN_08dd2428");
    virtual void notify2() __asm__("FUN_08dd2444");

    void request(int id, bool start) __asm__("FUN_08dd21cc");

private:
    CSGRouteTreeExtensionClientBaseBroker *m_broker;
    int m_24;
};
