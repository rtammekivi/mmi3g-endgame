#pragma interface

#include "CHBClientBase.h"

class CHBClient_08fde720;

class CSGVCardClientBaseBroker {
public:
    static CSGVCardClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08fde04c");
    void detach(CHBClient_08fde720 *client) __asm__("FUN_08fde0ec");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08fde07c");
    void request(int id, CHBClient_08fde720 *client) __asm__("FUN_08fde0c4");
    void cancel(int id, CHBClient_08fde720 *client) __asm__("FUN_08fde0d8");
};

class CHBClient_08fde720 {
public:
    CHBClient_08fde720();
    virtual ~CHBClient_08fde720();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGVCardClientBase : public CHBClient_08fde720, public CHBListener_093d4d2c {
public:
    CSGVCardClientBase(void *context);
    virtual ~CSGVCardClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fdde74");
    virtual int vf3() __asm__("FUN_08fddd74");
    virtual int vf4() __asm__("FUN_08fddd88");
    virtual int vf5() __asm__("FUN_08fddd9c");
    virtual int vf6() __asm__("FUN_08fdddb0");
    virtual int vf7() __asm__("FUN_08fdddc4");
    virtual int vf8() __asm__("FUN_08fdddd8");
    virtual int vf9() __asm__("FUN_08fdddec");
    virtual int vf10() __asm__("FUN_08fdde00");
    virtual int vf11() __asm__("FUN_08fdde14");
    virtual int vf12() __asm__("FUN_08fdde28");
    virtual void notify1() __asm__("FUN_08fdde48");
    virtual void notify2() __asm__("FUN_08fdde64");

    void request(int id, bool start) __asm__("FUN_08fddd2c");

private:
    CSGVCardClientBaseBroker *m_broker;
    int m_24;
};
