#pragma interface

#include "CHBClientBase.h"

class CHBClient_0913c34c;

class CSPHBluetoothPrioManagementClientBaseBroker {
public:
    static CSPHBluetoothPrioManagementClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0913bc70");
    void detach(CHBClient_0913c34c *client) __asm__("FUN_0913bd40");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0913bcd0");
    void request(int id, CHBClient_0913c34c *client) __asm__("FUN_0913bd18");
    void cancel(int id, CHBClient_0913c34c *client) __asm__("FUN_0913bd2c");
};

class CHBClient_0913c34c {
public:
    CHBClient_0913c34c();
    virtual ~CHBClient_0913c34c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHBluetoothPrioManagementClientBase : public CHBClient_0913c34c, public CHBListener_093d4d2c {
public:
    CSPHBluetoothPrioManagementClientBase(void *context);
    virtual ~CSPHBluetoothPrioManagementClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0913b0a4");
    virtual int vf3() __asm__("FUN_0913afcc");
    virtual int vf4() __asm__("FUN_0913afe0");
    virtual int vf5() __asm__("FUN_0913aff4");
    virtual int vf6() __asm__("FUN_0913b008");
    virtual int vf7() __asm__("FUN_0913b01c");
    virtual int vf8() __asm__("FUN_0913b030");
    virtual int vf9() __asm__("FUN_0913b044");
    virtual int vf10() __asm__("FUN_0913b058");
    virtual void notify1() __asm__("FUN_0913b078");
    virtual void notify2() __asm__("FUN_0913b094");

    void request(int id, bool start) __asm__("FUN_0913af84");

private:
    CSPHBluetoothPrioManagementClientBaseBroker *m_broker;
    int m_24;
};
