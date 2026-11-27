#pragma interface

#include "CHBClientBase.h"

class CHBClient_091cbd28;

class CSPPhonebookDownloadCtrlClientBaseBroker {
public:
    static CSPPhonebookDownloadCtrlClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091cb5cc");
    void detach(CHBClient_091cbd28 *client) __asm__("FUN_091cb66c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091cb5fc");
    void request(int id, CHBClient_091cbd28 *client) __asm__("FUN_091cb644");
    void cancel(int id, CHBClient_091cbd28 *client) __asm__("FUN_091cb658");
};

class CHBClient_091cbd28 {
public:
    CHBClient_091cbd28();
    virtual ~CHBClient_091cbd28();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPPhonebookDownloadCtrlClientBase : public CHBClient_091cbd28, public CHBListener_093d4d2c {
public:
    CSPPhonebookDownloadCtrlClientBase(void *context);
    virtual ~CSPPhonebookDownloadCtrlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091caa0c");
    virtual int vf3() __asm__("FUN_091ca8e4");
    virtual int vf4() __asm__("FUN_091ca8f8");
    virtual int vf5() __asm__("FUN_091ca90c");
    virtual int vf6() __asm__("FUN_091ca920");
    virtual int vf7() __asm__("FUN_091ca934");
    virtual int vf8() __asm__("FUN_091ca948");
    virtual int vf9() __asm__("FUN_091ca95c");
    virtual int vf10() __asm__("FUN_091ca970");
    virtual int vf11() __asm__("FUN_091ca984");
    virtual int vf12() __asm__("FUN_091ca998");
    virtual int vf13() __asm__("FUN_091ca9ac");
    virtual int vf14() __asm__("FUN_091ca9c0");
    virtual void notify1() __asm__("FUN_091ca9e0");
    virtual void notify2() __asm__("FUN_091ca9fc");

    void request(int id, bool start) __asm__("FUN_091ca89c");

private:
    CSPPhonebookDownloadCtrlClientBaseBroker *m_broker;
    int m_24;
};
