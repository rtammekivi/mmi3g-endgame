#pragma interface

#include "CHBClientBase.h"

class CHBClient_08769010;
class CBTAddressBytes;

class CSPHOnOffClientBaseBroker {
public:
    static CSPHOnOffClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08768818");
    void detach(CHBClient_08769010 *client) __asm__("FUN_087688e8");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08768878");
    void request(int id, CHBClient_08769010 *client) __asm__("FUN_087688c0");
    void cancel(int id, CHBClient_08769010 *client) __asm__("FUN_087688d4");
    const CBTAddressBytes &getBTDeviceAddress() const { return *(const CBTAddressBytes *)(m_0 + 0x88); }
    const int &btDeviceAddressState() const { return *(const int *)(m_0 + 0xbc); }

private:
    char m_0[0xc0];
};

class CHBClient_08769010 {
public:
    CHBClient_08769010();
    virtual ~CHBClient_08769010();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHOnOffClientBase : public CHBClient_08769010, public CHBListener_093d4d2c {
public:
    CSPHOnOffClientBase(void *context);
    virtual ~CSPHOnOffClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08768650");
    virtual int vf3() __asm__("FUN_08768500");
    virtual int vf4() __asm__("FUN_08768514");
    virtual int vf5() __asm__("FUN_08768528");
    virtual int vf6() __asm__("FUN_0876853c");
    virtual int vf7() __asm__("FUN_08768550");
    virtual int vf8() __asm__("FUN_08768564");
    virtual int vf9() __asm__("FUN_08768578");
    virtual int vf10() __asm__("FUN_0876858c");
    virtual int vf11() __asm__("FUN_087685a0");
    virtual int vf12() __asm__("FUN_087685b4");
    virtual int vf13() __asm__("FUN_087685c8");
    virtual int vf14() __asm__("FUN_087685dc");
    virtual int vf15() __asm__("FUN_087685f0");
    virtual int vf16() __asm__("FUN_08768604");
    virtual void notify1() __asm__("FUN_08768624");
    virtual void notify2() __asm__("FUN_08768640");

    void request(int id, bool start) __asm__("FUN_087684b8");

protected:
    CSPHOnOffClientBaseBroker *m_broker;
    int m_24;
};
