#pragma interface

#include "CHBClientBase.h"

class CHBClient_0876c280;

class CSGOnOffClientBaseBroker {
public:
    static CSGOnOffClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0876b680");
    void detach(CHBClient_0876c280 *client) __asm__("FUN_0876b750");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0876b6e0");
    void request(int id, CHBClient_0876c280 *client) __asm__("FUN_0876b728");
    void cancel(int id, CHBClient_0876c280 *client) __asm__("FUN_0876b73c");
};

class CHBClient_0876c280 {
public:
    CHBClient_0876c280();
    virtual ~CHBClient_0876c280();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGOnOffClientBase : public CHBClient_0876c280, public CHBListener_093d4d2c {
public:
    CSGOnOffClientBase(void *context);
    virtual ~CSGOnOffClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0876a0e8");
    virtual int vf3() __asm__("FUN_08769d40");
    virtual int vf4() __asm__("FUN_08769d54");
    virtual int vf5() __asm__("FUN_08769d68");
    virtual int vf6() __asm__("FUN_08769d7c");
    virtual int vf7() __asm__("FUN_08769d90");
    virtual int vf8() __asm__("FUN_08769da4");
    virtual int vf9() __asm__("FUN_08769db8");
    virtual int vf10() __asm__("FUN_08769dcc");
    virtual int vf11() __asm__("FUN_08769de0");
    virtual int vf12() __asm__("FUN_08769df4");
    virtual int vf13() __asm__("FUN_08769e08");
    virtual int vf14() __asm__("FUN_08769e1c");
    virtual int vf15() __asm__("FUN_08769e30");
    virtual int vf16() __asm__("FUN_08769e44");
    virtual int vf17() __asm__("FUN_08769e58");
    virtual int vf18() __asm__("FUN_08769e6c");
    virtual int vf19() __asm__("FUN_08769e80");
    virtual int vf20() __asm__("FUN_08769e94");
    virtual int vf21() __asm__("FUN_08769ea8");
    virtual int vf22() __asm__("FUN_08769ebc");
    virtual int vf23() __asm__("FUN_08769ed0");
    virtual int vf24() __asm__("FUN_08769ee4");
    virtual int vf25() __asm__("FUN_08769ef8");
    virtual int vf26() __asm__("FUN_08769f0c");
    virtual int vf27() __asm__("FUN_08769f20");
    virtual int vf28() __asm__("FUN_08769f34");
    virtual int vf29() __asm__("FUN_08769f48");
    virtual int vf30() __asm__("FUN_08769f5c");
    virtual int vf31() __asm__("FUN_08769f70");
    virtual int vf32() __asm__("FUN_08769f84");
    virtual int vf33() __asm__("FUN_08769f98");
    virtual int vf34() __asm__("FUN_08769fac");
    virtual int vf35() __asm__("FUN_08769fc0");
    virtual int vf36() __asm__("FUN_08769fd4");
    virtual int vf37() __asm__("FUN_08769fe8");
    virtual int vf38() __asm__("FUN_08769ffc");
    virtual int vf39() __asm__("FUN_0876a010");
    virtual int vf40() __asm__("FUN_0876a024");
    virtual int vf41() __asm__("FUN_0876a038");
    virtual int vf42() __asm__("FUN_0876a04c");
    virtual int vf43() __asm__("FUN_0876a060");
    virtual int vf44() __asm__("FUN_0876a074");
    virtual int vf45() __asm__("FUN_0876a088");
    virtual int vf46() __asm__("FUN_0876a09c");
    virtual void notify1() __asm__("FUN_0876a0bc");
    virtual void notify2() __asm__("FUN_0876a0d8");

    void request(int id, bool start) __asm__("FUN_08769cf8");
    void setOnOffState(int state) __asm__("FUN_08623794");

private:
    CSGOnOffClientBaseBroker *m_broker;
    int m_24;
};
