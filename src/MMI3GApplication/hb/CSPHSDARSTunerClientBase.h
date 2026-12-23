#pragma interface

#include "CHBClientBase.h"

class CHBClient_0871c598;

class CSPHSDARSTunerClientBaseBroker {
public:
    static CSPHSDARSTunerClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0871b7c0");
    void detach(CHBClient_0871c598 *client) __asm__("FUN_0871b890");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0871b820");
    void request(int id, CHBClient_0871c598 *client) __asm__("FUN_0871b868");
    void cancel(int id, CHBClient_0871c598 *client) __asm__("FUN_0871b87c");

    int m_0[46];
    int m_serviceState;
};

class CHBClient_0871c598 {
public:
    CHBClient_0871c598();
    virtual ~CHBClient_0871c598();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHSDARSTunerClientBase : public CHBClient_0871c598, public CHBListener_093d4d2c {
public:
    CSPHSDARSTunerClientBase(void *context);
    virtual ~CSPHSDARSTunerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0871b4f0");
    virtual int vf3() __asm__("FUN_0871b378");
    virtual int vf4() __asm__("FUN_0871b38c");
    virtual int vf5() __asm__("FUN_0871b3a0");
    virtual int vf6() __asm__("FUN_0871b3b4");
    virtual int vf7() __asm__("FUN_0871b3c8");
    virtual int vf8() __asm__("FUN_0871b3dc");
    virtual int vf9() __asm__("FUN_0871b3f0");
    virtual int vf10() __asm__("FUN_0871b404");
    virtual int vf11() __asm__("FUN_0871b418");
    virtual int vf12() __asm__("FUN_0871b42c");
    virtual int vf13() __asm__("FUN_0871b440");
    virtual int vf14() __asm__("FUN_0871b454");
    virtual int vf15() __asm__("FUN_0871b468");
    virtual int vf16() __asm__("FUN_0871b47c");
    virtual int vf17() __asm__("FUN_0871b490");
    virtual int vf18() __asm__("FUN_0871b4a4");
    virtual void notify1() __asm__("FUN_0871b4c4");
    virtual void notify2() __asm__("FUN_0871b4e0");

    void request(int id, bool start) __asm__("FUN_0871b330");
    const int &serviceState() const { return m_broker->m_serviceState; }

private:
    CSPHSDARSTunerClientBaseBroker *m_broker;
    int m_24;
};
