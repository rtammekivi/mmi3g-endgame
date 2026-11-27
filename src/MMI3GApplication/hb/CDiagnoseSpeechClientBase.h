#pragma interface

#include "CHBClientBase.h"

class CHBClient_090859e8;

class CDiagnoseSpeechClientBaseBroker {
public:
    static CDiagnoseSpeechClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_09084f78");
    void detach(CHBClient_090859e8 *client) __asm__("FUN_09085030");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_09084fc0");
    void request(int id, CHBClient_090859e8 *client) __asm__("FUN_09085008");
    void cancel(int id, CHBClient_090859e8 *client) __asm__("FUN_0908501c");
};

class CHBClient_090859e8 {
public:
    CHBClient_090859e8();
    virtual ~CHBClient_090859e8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CDiagnoseSpeechClientBase : public CHBClient_090859e8, public CHBListener_093d4d2c {
public:
    CDiagnoseSpeechClientBase(void *context);
    virtual ~CDiagnoseSpeechClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09083430");
    virtual int vf3() __asm__("FUN_090831b4");
    virtual int vf4() __asm__("FUN_090831c8");
    virtual int vf5() __asm__("FUN_090831dc");
    virtual int vf6() __asm__("FUN_090831f0");
    virtual int vf7() __asm__("FUN_09083204");
    virtual int vf8() __asm__("FUN_09083218");
    virtual int vf9() __asm__("FUN_0908322c");
    virtual int vf10() __asm__("FUN_09083240");
    virtual int vf11() __asm__("FUN_09083254");
    virtual int vf12() __asm__("FUN_09083268");
    virtual int vf13() __asm__("FUN_0908327c");
    virtual int vf14() __asm__("FUN_09083290");
    virtual int vf15() __asm__("FUN_090832a4");
    virtual int vf16() __asm__("FUN_090832b8");
    virtual int vf17() __asm__("FUN_090832cc");
    virtual int vf18() __asm__("FUN_090832e0");
    virtual int vf19() __asm__("FUN_090832f4");
    virtual int vf20() __asm__("FUN_09083308");
    virtual int vf21() __asm__("FUN_0908331c");
    virtual int vf22() __asm__("FUN_09083330");
    virtual int vf23() __asm__("FUN_09083344");
    virtual int vf24() __asm__("FUN_09083358");
    virtual int vf25() __asm__("FUN_0908336c");
    virtual int vf26() __asm__("FUN_09083380");
    virtual int vf27() __asm__("FUN_09083394");
    virtual int vf28() __asm__("FUN_090833a8");
    virtual int vf29() __asm__("FUN_090833bc");
    virtual int vf30() __asm__("FUN_090833d0");
    virtual int vf31() __asm__("FUN_090833e4");
    virtual void notify1() __asm__("FUN_09083404");
    virtual void notify2() __asm__("FUN_09083420");

    void request(int id, bool start) __asm__("FUN_0908316c");

private:
    CDiagnoseSpeechClientBaseBroker *m_broker;
    int m_24;
};
