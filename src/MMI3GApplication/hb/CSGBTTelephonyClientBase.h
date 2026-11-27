#pragma interface

#include "CHBClientBase.h"

class CHBClient_08fb7cf4;

class CSGBTTelephonyClientBaseBroker {
public:
    static CSGBTTelephonyClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08fb771c");
    void detach(CHBClient_08fb7cf4 *client) __asm__("FUN_08fb77bc");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08fb774c");
    void request(int id, CHBClient_08fb7cf4 *client) __asm__("FUN_08fb7794");
    void cancel(int id, CHBClient_08fb7cf4 *client) __asm__("FUN_08fb77a8");
};

class CHBClient_08fb7cf4 {
public:
    CHBClient_08fb7cf4();
    virtual ~CHBClient_08fb7cf4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGBTTelephonyClientBase : public CHBClient_08fb7cf4, public CHBListener_093d4d2c {
public:
    CSGBTTelephonyClientBase(void *context);
    virtual ~CSGBTTelephonyClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fb7670");
    virtual int vf3() __asm__("FUN_08fb75d4");
    virtual int vf4() __asm__("FUN_08fb75e8");
    virtual int vf5() __asm__("FUN_08fb75fc");
    virtual int vf6() __asm__("FUN_08fb7610");
    virtual int vf7() __asm__("FUN_08fb7624");
    virtual void notify1() __asm__("FUN_08fb7644");
    virtual void notify2() __asm__("FUN_08fb7660");

    void request(int id, bool start) __asm__("FUN_08fb758c");

private:
    CSGBTTelephonyClientBaseBroker *m_broker;
    int m_24;
};
