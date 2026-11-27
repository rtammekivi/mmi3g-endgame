#pragma interface

#include "CHBClientBase.h"

class CHBClient_091c88c4;

class CSPVCardClientBaseBroker {
public:
    static CSPVCardClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091c826c");
    void detach(CHBClient_091c88c4 *client) __asm__("FUN_091c830c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091c829c");
    void request(int id, CHBClient_091c88c4 *client) __asm__("FUN_091c82e4");
    void cancel(int id, CHBClient_091c88c4 *client) __asm__("FUN_091c82f8");
};

class CHBClient_091c88c4 {
public:
    CHBClient_091c88c4();
    virtual ~CHBClient_091c88c4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPVCardClientBase : public CHBClient_091c88c4, public CHBListener_093d4d2c {
public:
    CSPVCardClientBase(void *context);
    virtual ~CSPVCardClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091c7b5c");
    virtual int vf3() __asm__("FUN_091c7ad4");
    virtual int vf4() __asm__("FUN_091c7ae8");
    virtual int vf5() __asm__("FUN_091c7afc");
    virtual int vf6() __asm__("FUN_091c7b10");
    virtual void notify1() __asm__("FUN_091c7b30");
    virtual void notify2() __asm__("FUN_091c7b4c");

    void request(int id, bool start) __asm__("FUN_091c7a8c");

private:
    CSPVCardClientBaseBroker *m_broker;
    int m_24;
};
