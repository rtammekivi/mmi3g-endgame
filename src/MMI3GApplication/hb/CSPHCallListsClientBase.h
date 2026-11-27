#pragma interface

#include "CHBClientBase.h"

class CHBClient_091433f0;

class CSPHCallListsClientBaseBroker {
public:
    static CSPHCallListsClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_09142b98");
    void detach(CHBClient_091433f0 *client) __asm__("FUN_09142c50");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_09142be0");
    void request(int id, CHBClient_091433f0 *client) __asm__("FUN_09142c28");
    void cancel(int id, CHBClient_091433f0 *client) __asm__("FUN_09142c3c");
};

class CHBClient_091433f0 {
public:
    CHBClient_091433f0();
    virtual ~CHBClient_091433f0();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHCallListsClientBase : public CHBClient_091433f0, public CHBListener_093d4d2c {
public:
    CSPHCallListsClientBase(void *context);
    virtual ~CSPHCallListsClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09141b68");
    virtual int vf3() __asm__("FUN_09141a18");
    virtual int vf4() __asm__("FUN_09141a2c");
    virtual int vf5() __asm__("FUN_09141a40");
    virtual int vf6() __asm__("FUN_09141a54");
    virtual int vf7() __asm__("FUN_09141a68");
    virtual int vf8() __asm__("FUN_09141a7c");
    virtual int vf9() __asm__("FUN_09141a90");
    virtual int vf10() __asm__("FUN_09141aa4");
    virtual int vf11() __asm__("FUN_09141ab8");
    virtual int vf12() __asm__("FUN_09141acc");
    virtual int vf13() __asm__("FUN_09141ae0");
    virtual int vf14() __asm__("FUN_09141af4");
    virtual int vf15() __asm__("FUN_09141b08");
    virtual int vf16() __asm__("FUN_09141b1c");
    virtual void notify1() __asm__("FUN_09141b3c");
    virtual void notify2() __asm__("FUN_09141b58");

    void request(int id, bool start) __asm__("FUN_091419d0");

private:
    CSPHCallListsClientBaseBroker *m_broker;
    int m_24;
};
