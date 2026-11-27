#pragma interface

#include "CHBClientBase.h"

class CHBClient_09030e4c;

class CSGPersistencyAdminClientBaseBroker {
public:
    static CSGPersistencyAdminClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_09030430");
    void detach(CHBClient_09030e4c *client) __asm__("FUN_090304d4");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_09030478");
};

class CHBClient_09030e4c {
public:
    CHBClient_09030e4c();
    virtual ~CHBClient_09030e4c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGPersistencyAdminClientBase : public CHBClient_09030e4c, public CHBListener_093d4d2c {
public:
    CSGPersistencyAdminClientBase(void *context);
    virtual ~CSGPersistencyAdminClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0902ffd8");
    virtual int vf3() __asm__("FUN_0902fdc0");
    virtual int vf4() __asm__("FUN_0902fdd4");
    virtual int vf5() __asm__("FUN_0902fde8");
    virtual int vf6() __asm__("FUN_0902fdfc");
    virtual int vf7() __asm__("FUN_0902fe10");
    virtual int vf8() __asm__("FUN_0902fe24");
    virtual int vf9() __asm__("FUN_0902fe38");
    virtual int vf10() __asm__("FUN_0902fe4c");
    virtual int vf11() __asm__("FUN_0902fe60");
    virtual int vf12() __asm__("FUN_0902fe74");
    virtual int vf13() __asm__("FUN_0902fe88");
    virtual int vf14() __asm__("FUN_0902fe9c");
    virtual int vf15() __asm__("FUN_0902feb0");
    virtual int vf16() __asm__("FUN_0902fec4");
    virtual int vf17() __asm__("FUN_0902fed8");
    virtual int vf18() __asm__("FUN_0902feec");
    virtual int vf19() __asm__("FUN_0902ff00");
    virtual int vf20() __asm__("FUN_0902ff14");
    virtual int vf21() __asm__("FUN_0902ff28");
    virtual int vf22() __asm__("FUN_0902ff3c");
    virtual int vf23() __asm__("FUN_0902ff50");
    virtual int vf24() __asm__("FUN_0902ff64");
    virtual int vf25() __asm__("FUN_0902ff78");
    virtual int vf26() __asm__("FUN_0902ff8c");
    virtual void notify1() __asm__("FUN_0902ffac");
    virtual void notify2() __asm__("FUN_0902ffc8");

private:
    CSGPersistencyAdminClientBaseBroker *m_broker;
    int m_24;
};
