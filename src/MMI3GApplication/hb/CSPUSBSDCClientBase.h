#pragma interface

#include "CHBClientBase.h"

class CHBClient_089be8c8;

class CSPUSBSDCClientBaseBroker {
public:
    static CSPUSBSDCClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_089bdc08");
    void detach(CHBClient_089be8c8 *client) __asm__("FUN_089bdcd8");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_089bdc68");
    void request(int id, CHBClient_089be8c8 *client) __asm__("FUN_089bdcb0");
    void cancel(int id, CHBClient_089be8c8 *client) __asm__("FUN_089bdcc4");
};

class CHBClient_089be8c8 {
public:
    CHBClient_089be8c8();
    virtual ~CHBClient_089be8c8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPUSBSDCClientBase : public CHBClient_089be8c8, public CHBListener_093d4d2c {
public:
    CSPUSBSDCClientBase(void *context);
    virtual ~CSPUSBSDCClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_089bd888");
    virtual int vf3() __asm__("FUN_089bd75c");
    virtual int vf4() __asm__("FUN_089bd770");
    virtual int vf5() __asm__("FUN_089bd784");
    virtual int vf6() __asm__("FUN_089bd798");
    virtual int vf7() __asm__("FUN_089bd7ac");
    virtual int vf8() __asm__("FUN_089bd7c0");
    virtual int vf9() __asm__("FUN_089bd7d4");
    virtual int vf10() __asm__("FUN_089bd7ec");
    virtual int vf11() __asm__("FUN_089bd800");
    virtual int vf12() __asm__("FUN_089bd814");
    virtual int vf13() __asm__("FUN_089bd828");
    virtual int vf14() __asm__("FUN_089bd83c");
    virtual void notify1() __asm__("FUN_089bd85c");
    virtual void notify2() __asm__("FUN_089bd878");

    void request(int id, bool start) __asm__("FUN_089bd714");

private:
    CSPUSBSDCClientBaseBroker *m_broker;
    int m_24;
};
