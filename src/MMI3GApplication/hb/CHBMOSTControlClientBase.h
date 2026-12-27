#pragma interface

#include "CHBClientBase.h"

class CHBClient_08088cd0;

struct CHBMOSTControlData {
    char m_0[36];
    int m_availability;
    int m_connectionState;
    int m_availabilityState;
    int m_connectionStateState;
    int m_resultState;
    int m_result;
};

class CHBMOSTControlClientBaseBroker {
public:
    const CHBMOSTControlData &data() const { return m_data; }
    const int &connectionState() const { return m_data.m_connectionState; }
    static CHBMOSTControlClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08088570");
    void detach(CHBClient_08088cd0 *client) __asm__("FUN_08088640");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_080885d0");
    void request(int id, CHBClient_08088cd0 *client) __asm__("FUN_08088618");
    void cancel(int id, CHBClient_08088cd0 *client) __asm__("FUN_0808862c");

private:
    char m_0[64];
    CHBMOSTControlData m_data;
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
    virtual void onAvailability(const int &availability, const int &state) __asm__("FUN_08c5649c");
    virtual void onConnectionState(const int &connectionState, const int &state) __asm__("FUN_08c564b0");
    virtual void onRequest0(int kind) __asm__("FUN_08c564c4");
    virtual void onRequest1(int kind) __asm__("FUN_08c564d8");
    virtual void onRequest2(int kind) __asm__("FUN_08c564ec");
    virtual void onResult0(int result) __asm__("FUN_08c56500");
    virtual void onResult1(int result) __asm__("FUN_08c56514");
    virtual void onResult2(int result) __asm__("FUN_08c56528");
    virtual void onError(int id) __asm__("FUN_08c5653c");
    virtual void notify1() __asm__("FUN_08c5655c");
    virtual void notify2() __asm__("FUN_08c56578");

    void request(int id, bool start) __asm__("FUN_08c56454");
    const int &connectionState() const { return m_broker->connectionState(); }

private:
    CHBMOSTControlClientBaseBroker *m_broker;
    int m_sequence;
};
