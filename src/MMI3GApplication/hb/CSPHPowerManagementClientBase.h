#pragma interface

#include "CHBClientBase.h"

class CHBClient_0919d900;

class CSPHPowerManagementClientBaseBroker {
public:
    static CSPHPowerManagementClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0919d29c");
    void detach(CHBClient_0919d900 *client) __asm__("FUN_0919d36c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0919d2fc");
    void request(int id, CHBClient_0919d900 *client) __asm__("FUN_0919d344");
    void cancel(int id, CHBClient_0919d900 *client) __asm__("FUN_0919d358");
};

class CHBClient_0919d900 {
public:
    CHBClient_0919d900();
    virtual ~CHBClient_0919d900();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHPowerManagementClientBase : public CHBClient_0919d900, public CHBListener_093d4d2c {
public:
    CSPHPowerManagementClientBase(void *context);
    virtual ~CSPHPowerManagementClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0919cc50");
    virtual int vf3() __asm__("FUN_0919cbb4");
    virtual int vf4() __asm__("FUN_0919cbc8");
    virtual int vf5() __asm__("FUN_0919cbdc");
    virtual int vf6() __asm__("FUN_0919cbf0");
    virtual int vf7() __asm__("FUN_0919cc04");
    virtual void notify1() __asm__("FUN_0919cc24");
    virtual void notify2() __asm__("FUN_0919cc40");

    void request(int id, bool start) __asm__("FUN_0919cb6c");

private:
    CSPHPowerManagementClientBaseBroker *m_broker;
    int m_24;
};
