#pragma interface

#include "CHBClientBase.h"

class CHBClient_0844aa00;

class CSGDriveControlClientBaseBroker {
public:
    static CSGDriveControlClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0844a0c8");
    void detach(CHBClient_0844aa00 *client) __asm__("FUN_0844a180");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0844a110");
    void request(int id, CHBClient_0844aa00 *client) __asm__("FUN_0844a158");
    void cancel(int id, CHBClient_0844aa00 *client) __asm__("FUN_0844a16c");
};

class CHBClient_0844aa00 {
public:
    CHBClient_0844aa00();
    virtual ~CHBClient_0844aa00();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGDriveControlClientBase : public CHBClient_0844aa00, public CHBListener_093d4d2c {
public:
    CSGDriveControlClientBase(void *context);
    virtual ~CSGDriveControlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0844946c");
    virtual int vf3() __asm__("FUN_084492a4");
    virtual int vf4() __asm__("FUN_084492b8");
    virtual int vf5() __asm__("FUN_084492cc");
    virtual int vf6() __asm__("FUN_084492e0");
    virtual int vf7() __asm__("FUN_084492f4");
    virtual int vf8() __asm__("FUN_08449308");
    virtual int vf9() __asm__("FUN_0844931c");
    virtual int vf10() __asm__("FUN_08449330");
    virtual int vf11() __asm__("FUN_08449344");
    virtual int vf12() __asm__("FUN_08449358");
    virtual int vf13() __asm__("FUN_0844936c");
    virtual int vf14() __asm__("FUN_08449380");
    virtual int vf15() __asm__("FUN_08449394");
    virtual int vf16() __asm__("FUN_084493a8");
    virtual int vf17() __asm__("FUN_084493bc");
    virtual int vf18() __asm__("FUN_084493d0");
    virtual int vf19() __asm__("FUN_084493e4");
    virtual int vf20() __asm__("FUN_084493f8");
    virtual int vf21() __asm__("FUN_0844940c");
    virtual int vf22() __asm__("FUN_08449420");
    virtual void notify1() __asm__("FUN_08449440");
    virtual void notify2() __asm__("FUN_0844945c");

    void request(int id, bool start) __asm__("FUN_0844925c");

private:
    CSGDriveControlClientBaseBroker *m_broker;
    int m_24;
};
