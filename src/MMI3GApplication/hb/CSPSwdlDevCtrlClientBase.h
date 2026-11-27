#pragma interface

#include "CHBClientBase.h"

class CHBClient_086c3d20;

class CSPSwdlDevCtrlClientBaseBroker {
public:
    static CSPSwdlDevCtrlClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_086c2c84");
    void detach(CHBClient_086c3d20 *client) __asm__("FUN_086c2d54");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_086c2ce4");
    void request(int id, CHBClient_086c3d20 *client) __asm__("FUN_086c2d2c");
    void cancel(int id, CHBClient_086c3d20 *client) __asm__("FUN_086c2d40");
};

class CHBClient_086c3d20 {
public:
    CHBClient_086c3d20();
    virtual ~CHBClient_086c3d20();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPSwdlDevCtrlClientBase : public CHBClient_086c3d20, public CHBListener_093d4d2c {
public:
    CSPSwdlDevCtrlClientBase(void *context);
    virtual ~CSPSwdlDevCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_086c0d0c");
    virtual int vf3() __asm__("FUN_086c093c");
    virtual int vf4() __asm__("FUN_086c0950");
    virtual int vf5() __asm__("FUN_086c0964");
    virtual int vf6() __asm__("FUN_086c0978");
    virtual int vf7() __asm__("FUN_086c098c");
    virtual int vf8() __asm__("FUN_086c09a0");
    virtual int vf9() __asm__("FUN_086c09b4");
    virtual int vf10() __asm__("FUN_086c09c8");
    virtual int vf11() __asm__("FUN_086c09dc");
    virtual int vf12() __asm__("FUN_086c09f0");
    virtual int vf13() __asm__("FUN_086c0a04");
    virtual int vf14() __asm__("FUN_086c0a18");
    virtual int vf15() __asm__("FUN_086c0a2c");
    virtual int vf16() __asm__("FUN_086c0a40");
    virtual int vf17() __asm__("FUN_086c0a54");
    virtual int vf18() __asm__("FUN_086c0a68");
    virtual int vf19() __asm__("FUN_086c0a7c");
    virtual int vf20() __asm__("FUN_086c0a90");
    virtual int vf21() __asm__("FUN_086c0aa4");
    virtual int vf22() __asm__("FUN_086c0ab8");
    virtual int vf23() __asm__("FUN_086c0acc");
    virtual int vf24() __asm__("FUN_086c0ae0");
    virtual int vf25() __asm__("FUN_086c0af4");
    virtual int vf26() __asm__("FUN_086c0b08");
    virtual int vf27() __asm__("FUN_086c0b1c");
    virtual int vf28() __asm__("FUN_086c0b30");
    virtual int vf29() __asm__("FUN_086c0b44");
    virtual int vf30() __asm__("FUN_086c0b58");
    virtual int vf31() __asm__("FUN_086c0b6c");
    virtual int vf32() __asm__("FUN_086c0b80");
    virtual int vf33() __asm__("FUN_086c0b94");
    virtual int vf34() __asm__("FUN_086c0ba8");
    virtual int vf35() __asm__("FUN_086c0bbc");
    virtual int vf36() __asm__("FUN_086c0bd0");
    virtual int vf37() __asm__("FUN_086c0be4");
    virtual int vf38() __asm__("FUN_086c0bf8");
    virtual int vf39() __asm__("FUN_086c0c0c");
    virtual int vf40() __asm__("FUN_086c0c20");
    virtual int vf41() __asm__("FUN_086c0c34");
    virtual int vf42() __asm__("FUN_086c0c48");
    virtual int vf43() __asm__("FUN_086c0c5c");
    virtual int vf44() __asm__("FUN_086c0c70");
    virtual int vf45() __asm__("FUN_086c0c84");
    virtual int vf46() __asm__("FUN_086c0c98");
    virtual int vf47() __asm__("FUN_086c0cac");
    virtual int vf48() __asm__("FUN_086c0cc0");
    virtual void notify1() __asm__("FUN_086c0ce0");
    virtual void notify2() __asm__("FUN_086c0cfc");

    void request(int id, bool start) __asm__("FUN_086c08f4");

private:
    CSPSwdlDevCtrlClientBaseBroker *m_broker;
    int m_24;
};
