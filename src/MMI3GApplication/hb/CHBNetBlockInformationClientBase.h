#pragma interface

#include "CHBClientBase.h"

class CHBClient_08dea980;

class CHBNetBlockInformationClientBaseBroker {
public:
    static CHBNetBlockInformationClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08dea1a4");
    void detach(CHBClient_08dea980 *client) __asm__("FUN_08dea274");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08dea204");
    void request(int id, CHBClient_08dea980 *client) __asm__("FUN_08dea24c");
    void cancel(int id, CHBClient_08dea980 *client) __asm__("FUN_08dea260");
};

class CHBClient_08dea980 {
public:
    CHBClient_08dea980();
    virtual ~CHBClient_08dea980();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBNetBlockInformationClientBase : public CHBClient_08dea980, public CHBListener_093d4d2c {
public:
    CHBNetBlockInformationClientBase(void *context);
    virtual ~CHBNetBlockInformationClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08de956c");
    virtual int vf3() __asm__("FUN_08de946c");
    virtual int vf4() __asm__("FUN_08de9480");
    virtual int vf5() __asm__("FUN_08de9494");
    virtual int vf6() __asm__("FUN_08de94a8");
    virtual int vf7() __asm__("FUN_08de94bc");
    virtual int vf8() __asm__("FUN_08de94d0");
    virtual int vf9() __asm__("FUN_08de94e4");
    virtual int vf10() __asm__("FUN_08de94f8");
    virtual int vf11() __asm__("FUN_08de950c");
    virtual int vf12() __asm__("FUN_08de9520");
    virtual void notify1() __asm__("FUN_08de9540");
    virtual void notify2() __asm__("FUN_08de955c");

    void request(int id, bool start) __asm__("FUN_08de9424");

private:
    CHBNetBlockInformationClientBaseBroker *m_broker;
    int m_24;
};
