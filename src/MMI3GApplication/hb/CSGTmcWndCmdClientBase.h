#pragma interface

#include "CHBClientBase.h"

class CHBClient_08d5f9f8;

class CSGTmcWndCmdClientBaseBroker {
public:
    static CSGTmcWndCmdClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08d5f074");
    void detach(CHBClient_08d5f9f8 *client) __asm__("FUN_08d5f114");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08d5f0a4");
    void request(int id, CHBClient_08d5f9f8 *client) __asm__("FUN_08d5f0ec");
    void cancel(int id, CHBClient_08d5f9f8 *client) __asm__("FUN_08d5f100");
};

class CHBClient_08d5f9f8 {
public:
    CHBClient_08d5f9f8();
    virtual ~CHBClient_08d5f9f8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGTmcWndCmdClientBase : public CHBClient_08d5f9f8, public CHBListener_093d4d2c {
public:
    CSGTmcWndCmdClientBase(void *context);
    virtual ~CSGTmcWndCmdClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08d5ee8c");
    virtual int vf3() __asm__("FUN_08d5ed00");
    virtual int vf4() __asm__("FUN_08d5ed14");
    virtual int vf5() __asm__("FUN_08d5ed28");
    virtual int vf6() __asm__("FUN_08d5ed3c");
    virtual int vf7() __asm__("FUN_08d5ed50");
    virtual int vf8() __asm__("FUN_08d5ed64");
    virtual int vf9() __asm__("FUN_08d5ed78");
    virtual int vf10() __asm__("FUN_08d5ed8c");
    virtual int vf11() __asm__("FUN_08d5eda0");
    virtual int vf12() __asm__("FUN_08d5edb4");
    virtual int vf13() __asm__("FUN_08d5edc8");
    virtual int vf14() __asm__("FUN_08d5eddc");
    virtual int vf15() __asm__("FUN_08d5edf0");
    virtual int vf16() __asm__("FUN_08d5ee04");
    virtual int vf17() __asm__("FUN_08d5ee18");
    virtual int vf18() __asm__("FUN_08d5ee2c");
    virtual int vf19() __asm__("FUN_08d5ee40");
    virtual void notify1() __asm__("FUN_08d5ee60");
    virtual void notify2() __asm__("FUN_08d5ee7c");

    void request(int id, bool start) __asm__("FUN_08d5ecb8");

private:
    CSGTmcWndCmdClientBaseBroker *m_broker;
    int m_24;
};
