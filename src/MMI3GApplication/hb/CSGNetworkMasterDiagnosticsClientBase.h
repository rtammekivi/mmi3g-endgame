#pragma interface

#include "CHBClientBase.h"

class CHBClient_0937433c;

class CSGNetworkMasterDiagnosticsClientBaseBroker {
public:
    static CSGNetworkMasterDiagnosticsClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_09373cf8");
    void detach(CHBClient_0937433c *client) __asm__("FUN_09373d98");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_09373d28");
    void request(int id, CHBClient_0937433c *client) __asm__("FUN_09373d70");
    void cancel(int id, CHBClient_0937433c *client) __asm__("FUN_09373d84");
};

class CHBClient_0937433c {
public:
    CHBClient_0937433c();
    virtual ~CHBClient_0937433c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGNetworkMasterDiagnosticsClientBase : public CHBClient_0937433c, public CHBListener_093d4d2c {
public:
    CSGNetworkMasterDiagnosticsClientBase(void *context);
    virtual ~CSGNetworkMasterDiagnosticsClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09373bb0");
    virtual int vf3() __asm__("FUN_09373ab0");
    virtual int vf4() __asm__("FUN_09373ac4");
    virtual int vf5() __asm__("FUN_09373ad8");
    virtual int vf6() __asm__("FUN_09373aec");
    virtual int vf7() __asm__("FUN_09373b00");
    virtual int vf8() __asm__("FUN_09373b14");
    virtual int vf9() __asm__("FUN_09373b28");
    virtual int vf10() __asm__("FUN_09373b3c");
    virtual int vf11() __asm__("FUN_09373b50");
    virtual int vf12() __asm__("FUN_09373b64");
    virtual void notify1() __asm__("FUN_09373b84");
    virtual void notify2() __asm__("FUN_09373ba0");

    void request(int id, bool start) __asm__("FUN_09373a68");

private:
    CSGNetworkMasterDiagnosticsClientBaseBroker *m_broker;
    int m_24;
};
