#pragma interface

#include "CHBClientBase.h"

class CHBClient_0848d0c0;

class CSGDTCPSetupClientBaseBroker {
public:
    static CSGDTCPSetupClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0848c8e4");
    void detach(CHBClient_0848d0c0 *client) __asm__("FUN_0848c984");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0848c914");
    void request(int id, CHBClient_0848d0c0 *client) __asm__("FUN_0848c95c");
    void cancel(int id, CHBClient_0848d0c0 *client) __asm__("FUN_0848c970");
};

class CHBClient_0848d0c0 {
public:
    CHBClient_0848d0c0();
    virtual ~CHBClient_0848d0c0();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGDTCPSetupClientBase : public CHBClient_0848d0c0, public CHBListener_093d4d2c {
public:
    CSGDTCPSetupClientBase(void *context);
    virtual ~CSGDTCPSetupClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0848c798");
    virtual int vf3() __asm__("FUN_0848c684");
    virtual int vf4() __asm__("FUN_0848c698");
    virtual int vf5() __asm__("FUN_0848c6ac");
    virtual int vf6() __asm__("FUN_0848c6c0");
    virtual int vf7() __asm__("FUN_0848c6d4");
    virtual int vf8() __asm__("FUN_0848c6e8");
    virtual int vf9() __asm__("FUN_0848c6fc");
    virtual int vf10() __asm__("FUN_0848c710");
    virtual int vf11() __asm__("FUN_0848c724");
    virtual int vf12() __asm__("FUN_0848c738");
    virtual int vf13() __asm__("FUN_0848c74c");
    virtual void notify1() __asm__("FUN_0848c76c");
    virtual void notify2() __asm__("FUN_0848c788");

    void request(int id, bool start) __asm__("FUN_0848c63c");

private:
    CSGDTCPSetupClientBaseBroker *m_broker;
    int m_24;
};
