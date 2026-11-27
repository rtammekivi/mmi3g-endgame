#pragma interface

#include "CHBClientBase.h"

class CHBClient_08f6aed4;

class CSGBrowserClientBaseBroker {
public:
    static CSGBrowserClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08f6a180");
    void detach(CHBClient_08f6aed4 *client) __asm__("FUN_08f6a220");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08f6a1b0");
    void request(int id, CHBClient_08f6aed4 *client) __asm__("FUN_08f6a1f8");
    void cancel(int id, CHBClient_08f6aed4 *client) __asm__("FUN_08f6a20c");
};

class CHBClient_08f6aed4 {
public:
    CHBClient_08f6aed4();
    virtual ~CHBClient_08f6aed4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGBrowserClientBase : public CHBClient_08f6aed4, public CHBListener_093d4d2c {
public:
    CSGBrowserClientBase(void *context);
    virtual ~CSGBrowserClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08f68374");
    virtual int vf3() __asm__("FUN_08f67ea0");
    virtual int vf4() __asm__("FUN_08f67eb4");
    virtual int vf5() __asm__("FUN_08f67ec8");
    virtual int vf6() __asm__("FUN_08f67edc");
    virtual int vf7() __asm__("FUN_08f67ef0");
    virtual int vf8() __asm__("FUN_08f67f04");
    virtual int vf9() __asm__("FUN_08f67f18");
    virtual int vf10() __asm__("FUN_08f67f2c");
    virtual int vf11() __asm__("FUN_08f67f40");
    virtual int vf12() __asm__("FUN_08f67f54");
    virtual int vf13() __asm__("FUN_08f67f68");
    virtual int vf14() __asm__("FUN_08f67f7c");
    virtual int vf15() __asm__("FUN_08f67f90");
    virtual int vf16() __asm__("FUN_08f67fa4");
    virtual int vf17() __asm__("FUN_08f67fb8");
    virtual int vf18() __asm__("FUN_08f67fcc");
    virtual int vf19() __asm__("FUN_08f67fe0");
    virtual int vf20() __asm__("FUN_08f67ff4");
    virtual int vf21() __asm__("FUN_08f68008");
    virtual int vf22() __asm__("FUN_08f6801c");
    virtual int vf23() __asm__("FUN_08f68030");
    virtual int vf24() __asm__("FUN_08f68044");
    virtual int vf25() __asm__("FUN_08f68058");
    virtual int vf26() __asm__("FUN_08f6806c");
    virtual int vf27() __asm__("FUN_08f68080");
    virtual int vf28() __asm__("FUN_08f68094");
    virtual int vf29() __asm__("FUN_08f680a8");
    virtual int vf30() __asm__("FUN_08f680bc");
    virtual int vf31() __asm__("FUN_08f680d0");
    virtual int vf32() __asm__("FUN_08f680e4");
    virtual int vf33() __asm__("FUN_08f680f8");
    virtual int vf34() __asm__("FUN_08f6810c");
    virtual int vf35() __asm__("FUN_08f68120");
    virtual int vf36() __asm__("FUN_08f68134");
    virtual int vf37() __asm__("FUN_08f68148");
    virtual int vf38() __asm__("FUN_08f6815c");
    virtual int vf39() __asm__("FUN_08f68170");
    virtual int vf40() __asm__("FUN_08f68184");
    virtual int vf41() __asm__("FUN_08f68198");
    virtual int vf42() __asm__("FUN_08f681ac");
    virtual int vf43() __asm__("FUN_08f681c0");
    virtual int vf44() __asm__("FUN_08f681d4");
    virtual int vf45() __asm__("FUN_08f681e8");
    virtual int vf46() __asm__("FUN_08f681fc");
    virtual int vf47() __asm__("FUN_08f68210");
    virtual int vf48() __asm__("FUN_08f68224");
    virtual int vf49() __asm__("FUN_08f68238");
    virtual int vf50() __asm__("FUN_08f6824c");
    virtual int vf51() __asm__("FUN_08f68260");
    virtual int vf52() __asm__("FUN_08f68274");
    virtual int vf53() __asm__("FUN_08f68288");
    virtual int vf54() __asm__("FUN_08f6829c");
    virtual int vf55() __asm__("FUN_08f682b0");
    virtual int vf56() __asm__("FUN_08f682c4");
    virtual int vf57() __asm__("FUN_08f682d8");
    virtual int vf58() __asm__("FUN_08f682ec");
    virtual int vf59() __asm__("FUN_08f68300");
    virtual int vf60() __asm__("FUN_08f68314");
    virtual int vf61() __asm__("FUN_08f68328");
    virtual void notify1() __asm__("FUN_08f68348");
    virtual void notify2() __asm__("FUN_08f68364");

    void request(int id, bool start) __asm__("FUN_08f67e58");

private:
    CSGBrowserClientBaseBroker *m_broker;
    int m_24;
};
