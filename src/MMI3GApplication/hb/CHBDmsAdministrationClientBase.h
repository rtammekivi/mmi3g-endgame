#pragma interface

#include "CHBClientBase.h"

class CHBClient_08f5acb8;

class CHBDmsAdministrationClientBaseBroker {
public:
    static CHBDmsAdministrationClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08f5a304");
    void detach(CHBClient_08f5acb8 *client) __asm__("FUN_08f5a3bc");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08f5a34c");
    void request(int id, CHBClient_08f5acb8 *client) __asm__("FUN_08f5a394");
    void cancel(int id, CHBClient_08f5acb8 *client) __asm__("FUN_08f5a3a8");
};

class CHBClient_08f5acb8 {
public:
    CHBClient_08f5acb8();
    virtual ~CHBClient_08f5acb8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBDmsAdministrationClientBase : public CHBClient_08f5acb8, public CHBListener_093d4d2c {
public:
    CHBDmsAdministrationClientBase(void *context);
    virtual ~CHBDmsAdministrationClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08f59fa4");
    virtual int vf3() __asm__("FUN_08f59d50");
    virtual int vf4() __asm__("FUN_08f59d64");
    virtual int vf5() __asm__("FUN_08f59d78");
    virtual int vf6() __asm__("FUN_08f59d8c");
    virtual int vf7() __asm__("FUN_08f59da0");
    virtual int vf8() __asm__("FUN_08f59db4");
    virtual int vf9() __asm__("FUN_08f59dc8");
    virtual int vf10() __asm__("FUN_08f59ddc");
    virtual int vf11() __asm__("FUN_08f59df0");
    virtual int vf12() __asm__("FUN_08f59e04");
    virtual int vf13() __asm__("FUN_08f59e18");
    virtual int vf14() __asm__("FUN_08f59e2c");
    virtual int vf15() __asm__("FUN_08f59e40");
    virtual int vf16() __asm__("FUN_08f59e54");
    virtual int vf17() __asm__("FUN_08f59e68");
    virtual int vf18() __asm__("FUN_08f59e7c");
    virtual int vf19() __asm__("FUN_08f59e90");
    virtual int vf20() __asm__("FUN_08f59ea4");
    virtual int vf21() __asm__("FUN_08f59eb8");
    virtual int vf22() __asm__("FUN_08f59ecc");
    virtual int vf23() __asm__("FUN_08f59ee0");
    virtual int vf24() __asm__("FUN_08f59ef4");
    virtual int vf25() __asm__("FUN_08f59f08");
    virtual int vf26() __asm__("FUN_08f59f1c");
    virtual int vf27() __asm__("FUN_08f59f30");
    virtual int vf28() __asm__("FUN_08f59f44");
    virtual int vf29() __asm__("FUN_08f59f58");
    virtual void notify1() __asm__("FUN_08f59f78");
    virtual void notify2() __asm__("FUN_08f59f94");

    void request(int id, bool start) __asm__("FUN_08f59d08");

private:
    CHBDmsAdministrationClientBaseBroker *m_broker;
    int m_24;
};
