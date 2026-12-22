#pragma interface

#include "CHBClientBase.h"

class CHBClient_08088cd0;

class CHBMOSTControlClientBaseBroker {
public:
    const int &connectionState() const { return m_data.m_connectionState; }
    static CHBMOSTControlClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08088570");
    void detach(CHBClient_08088cd0 *client) __asm__("FUN_08088640");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_080885d0");
    void request(int id, CHBClient_08088cd0 *client) __asm__("FUN_08088618");
    void cancel(int id, CHBClient_08088cd0 *client) __asm__("FUN_0808862c");

private:
    char m_0[100];
    struct {
        int m_0;
        int m_connectionState;
    } m_data;
};

class CHBClient_08088cd0 {
public:
    CHBClient_08088cd0();
    virtual ~CHBClient_08088cd0();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBMOSTControlClientBase : public CHBClient_08088cd0, public CHBListener_093d4d2c {
public:
    CHBMOSTControlClientBase(void *context);
    virtual ~CHBMOSTControlClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08c56588");
    virtual int vf3() __asm__("FUN_08c5649c");
    virtual int vf4() __asm__("FUN_08c564b0");
    virtual int vf5() __asm__("FUN_08c564c4");
    virtual int vf6() __asm__("FUN_08c564d8");
    virtual int vf7() __asm__("FUN_08c564ec");
    virtual int vf8() __asm__("FUN_08c56500");
    virtual int vf9() __asm__("FUN_08c56514");
    virtual int vf10() __asm__("FUN_08c56528");
    virtual int vf11() __asm__("FUN_08c5653c");
    virtual void notify1() __asm__("FUN_08c5655c");
    virtual void notify2() __asm__("FUN_08c56578");

    void request(int id, bool start) __asm__("FUN_08c56454");
    const int &connectionState() const { return m_broker->connectionState(); }

private:
    CHBMOSTControlClientBaseBroker *m_broker;
    int m_24;
};
