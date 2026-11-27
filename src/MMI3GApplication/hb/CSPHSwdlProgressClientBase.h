#pragma interface

#include "CHBClientBase.h"

class CHBClient_087272b4;

class CSPHSwdlProgressClientBaseBroker {
public:
    static CSPHSwdlProgressClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08726998");
    void detach(CHBClient_087272b4 *client) __asm__("FUN_08726a50");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_087269e0");
    void request(int id, CHBClient_087272b4 *client) __asm__("FUN_08726a28");
    void cancel(int id, CHBClient_087272b4 *client) __asm__("FUN_08726a3c");
};

class CHBClient_087272b4 {
public:
    CHBClient_087272b4();
    virtual ~CHBClient_087272b4();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHSwdlProgressClientBase : public CHBClient_087272b4, public CHBListener_093d4d2c {
public:
    CSPHSwdlProgressClientBase(void *context);
    virtual ~CSPHSwdlProgressClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_087258e0");
    virtual int vf3() __asm__("FUN_087257a4");
    virtual int vf4() __asm__("FUN_087257b8");
    virtual int vf5() __asm__("FUN_087257cc");
    virtual int vf6() __asm__("FUN_087257e0");
    virtual int vf7() __asm__("FUN_087257f4");
    virtual int vf8() __asm__("FUN_08725808");
    virtual int vf9() __asm__("FUN_0872581c");
    virtual int vf10() __asm__("FUN_08725830");
    virtual int vf11() __asm__("FUN_08725844");
    virtual int vf12() __asm__("FUN_08725858");
    virtual int vf13() __asm__("FUN_0872586c");
    virtual int vf14() __asm__("FUN_08725880");
    virtual int vf15() __asm__("FUN_08725894");
    virtual void notify1() __asm__("FUN_087258b4");
    virtual void notify2() __asm__("FUN_087258d0");

    void request(int id, bool start) __asm__("FUN_0872575c");

private:
    CSPHSwdlProgressClientBaseBroker *m_broker;
    int m_24;
};
