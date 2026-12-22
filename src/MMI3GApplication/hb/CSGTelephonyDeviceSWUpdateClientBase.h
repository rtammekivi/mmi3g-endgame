#pragma interface

#include "CHBClientBase.h"

class CASWDLByteList;
class CHBClient_08fe3614;

class CSGTelephonyDeviceSWUpdateClientBaseBroker {
public:
    static CSGTelephonyDeviceSWUpdateClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08fe2ebc");
    void detach(CHBClient_08fe3614 *client) __asm__("FUN_08fe2f5c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08fe2eec");
    void request(int id, CHBClient_08fe3614 *client) __asm__("FUN_08fe2f34");
    void cancel(int id, CHBClient_08fe3614 *client) __asm__("FUN_08fe2f48");
};

class CHBClient_08fe3614 {
public:
    CHBClient_08fe3614();
    virtual ~CHBClient_08fe3614();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGTelephonyDeviceSWUpdateClientBase : public CHBClient_08fe3614, public CHBListener_093d4d2c {
public:
    CSGTelephonyDeviceSWUpdateClientBase(void *context);
    virtual ~CSGTelephonyDeviceSWUpdateClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fe2d50");
    virtual int vf3() __asm__("FUN_08fe2c50");
    virtual int vf4() __asm__("FUN_08fe2c64");
    virtual int vf5() __asm__("FUN_08fe2c78");
    virtual int vf6() __asm__("FUN_08fe2c8c");
    virtual int vf7() __asm__("FUN_08fe2ca0");
    virtual int vf8() __asm__("FUN_08fe2cb4");
    virtual int vf9() __asm__("FUN_08fe2cc8");
    virtual int vf10() __asm__("FUN_08fe2cdc");
    virtual int vf11() __asm__("FUN_08fe2cf0");
    virtual int vf12() __asm__("FUN_08fe2d04");
    virtual void notify1() __asm__("FUN_08fe2d24");
    virtual void notify2() __asm__("FUN_08fe2d40");

    void request(int id, bool start) __asm__("FUN_08fe2c08");
    int requestStartUpdate(int size) __asm__("FUN_086ad180");
    int requestTransferData(const CASWDLByteList &block) __asm__("FUN_086ad1c0");

private:
    CSGTelephonyDeviceSWUpdateClientBaseBroker *m_broker;
    int m_24;
};
