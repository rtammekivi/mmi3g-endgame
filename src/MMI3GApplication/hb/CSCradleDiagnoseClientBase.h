#pragma interface

#include "CHBClientBase.h"

class CHBClient_0919ad04;

class CSCradleDiagnoseClientBaseBroker {
public:
    static CSCradleDiagnoseClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0919a5f4");
    void detach(CHBClient_0919ad04 *client) __asm__("FUN_0919a6ac");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0919a63c");
    void request(int id, CHBClient_0919ad04 *client) __asm__("FUN_0919a684");
    void cancel(int id, CHBClient_0919ad04 *client) __asm__("FUN_0919a698");
};

class CHBClient_0919ad04 {
public:
    CHBClient_0919ad04();
    virtual ~CHBClient_0919ad04();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSCradleDiagnoseClientBase : public CHBClient_0919ad04, public CHBListener_093d4d2c {
public:
    CSCradleDiagnoseClientBase(void *context);
    virtual ~CSCradleDiagnoseClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09199b34");
    virtual int vf3() __asm__("FUN_09199a34");
    virtual int vf4() __asm__("FUN_09199a48");
    virtual int vf5() __asm__("FUN_09199a5c");
    virtual int vf6() __asm__("FUN_09199a70");
    virtual int vf7() __asm__("FUN_09199a84");
    virtual int vf8() __asm__("FUN_09199a98");
    virtual int vf9() __asm__("FUN_09199aac");
    virtual int vf10() __asm__("FUN_09199ac0");
    virtual int vf11() __asm__("FUN_09199ad4");
    virtual int vf12() __asm__("FUN_09199ae8");
    virtual void notify1() __asm__("FUN_09199b08");
    virtual void notify2() __asm__("FUN_09199b24");

    void request(int id, bool start) __asm__("FUN_091999ec");

private:
    CSCradleDiagnoseClientBaseBroker *m_broker;
    int m_24;
};
