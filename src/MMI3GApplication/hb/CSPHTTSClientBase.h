#pragma interface

#include "CHBClientBase.h"

class CHBClient_087386a8;

class CSPHTTSClientBaseBroker {
public:
    static CSPHTTSClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08737b4c");
    void detach(CHBClient_087386a8 *client) __asm__("FUN_08737c1c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08737bac");
    void request(int id, CHBClient_087386a8 *client) __asm__("FUN_08737bf4");
    void cancel(int id, CHBClient_087386a8 *client) __asm__("FUN_08737c08");
};

class CHBClient_087386a8 {
public:
    CHBClient_087386a8();
    virtual ~CHBClient_087386a8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHTTSClientBase : public CHBClient_087386a8, public CHBListener_093d4d2c {
public:
    CSPHTTSClientBase(void *context);
    virtual ~CSPHTTSClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08737718");
    virtual int vf3() __asm__("FUN_0873749c");
    virtual int vf4() __asm__("FUN_087374b0");
    virtual int vf5() __asm__("FUN_087374c4");
    virtual int vf6() __asm__("FUN_087374d8");
    virtual int vf7() __asm__("FUN_087374ec");
    virtual int vf8() __asm__("FUN_08737500");
    virtual int vf9() __asm__("FUN_08737514");
    virtual int vf10() __asm__("FUN_08737528");
    virtual int vf11() __asm__("FUN_0873753c");
    virtual int vf12() __asm__("FUN_08737550");
    virtual int vf13() __asm__("FUN_08737564");
    virtual int vf14() __asm__("FUN_08737578");
    virtual int vf15() __asm__("FUN_0873758c");
    virtual int vf16() __asm__("FUN_087375a0");
    virtual int vf17() __asm__("FUN_087375b4");
    virtual int vf18() __asm__("FUN_087375c8");
    virtual int vf19() __asm__("FUN_087375dc");
    virtual int vf20() __asm__("FUN_087375f0");
    virtual int vf21() __asm__("FUN_08737604");
    virtual int vf22() __asm__("FUN_08737618");
    virtual int vf23() __asm__("FUN_0873762c");
    virtual int vf24() __asm__("FUN_08737640");
    virtual int vf25() __asm__("FUN_08737654");
    virtual int vf26() __asm__("FUN_08737668");
    virtual int vf27() __asm__("FUN_0873767c");
    virtual int vf28() __asm__("FUN_08737690");
    virtual int vf29() __asm__("FUN_087376a4");
    virtual int vf30() __asm__("FUN_087376b8");
    virtual int vf31() __asm__("FUN_087376cc");
    virtual void notify1() __asm__("FUN_087376ec");
    virtual void notify2() __asm__("FUN_08737708");

    void request(int id, bool start) __asm__("FUN_08737454");

private:
    CSPHTTSClientBaseBroker *m_broker;
    int m_24;
};
