#pragma interface

#include "CHBClientBase.h"

class CHBClient_0848b154;

class CSGBluetoothDeviceClientBaseBroker {
public:
    static CSGBluetoothDeviceClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0848a5ac");
    void detach(CHBClient_0848b154 *client) __asm__("FUN_0848a64c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0848a5dc");
    void request(int id, CHBClient_0848b154 *client) __asm__("FUN_0848a624");
    void cancel(int id, CHBClient_0848b154 *client) __asm__("FUN_0848a638");
};

class CHBClient_0848b154 {
public:
    CHBClient_0848b154();
    virtual ~CHBClient_0848b154();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGBluetoothDeviceClientBase : public CHBClient_0848b154, public CHBListener_093d4d2c {
public:
    CSGBluetoothDeviceClientBase(void *context);
    virtual ~CSGBluetoothDeviceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fd1a64");
    virtual int vf3() __asm__("FUN_08fd1838");
    virtual int vf4() __asm__("FUN_08fd184c");
    virtual int vf5() __asm__("FUN_08fd1860");
    virtual int vf6() __asm__("FUN_08fd1874");
    virtual int vf7() __asm__("FUN_08fd1888");
    virtual int vf8() __asm__("FUN_08fd189c");
    virtual int vf9() __asm__("FUN_08fd18b0");
    virtual int vf10() __asm__("FUN_08fd18c4");
    virtual int vf11() __asm__("FUN_08fd18d8");
    virtual int vf12() __asm__("FUN_08fd18ec");
    virtual int vf13() __asm__("FUN_08fd1900");
    virtual int vf14() __asm__("FUN_08fd1914");
    virtual int vf15() __asm__("FUN_08fd1928");
    virtual int vf16() __asm__("FUN_08fd193c");
    virtual int vf17() __asm__("FUN_08fd1950");
    virtual int vf18() __asm__("FUN_08fd1964");
    virtual int vf19() __asm__("FUN_08fd1978");
    virtual int vf20() __asm__("FUN_08fd198c");
    virtual int vf21() __asm__("FUN_08fd19a0");
    virtual int vf22() __asm__("FUN_08fd19b4");
    virtual int vf23() __asm__("FUN_08fd19c8");
    virtual int vf24() __asm__("FUN_08fd19dc");
    virtual int vf25() __asm__("FUN_08fd19f0");
    virtual int vf26() __asm__("FUN_08fd1a04");
    virtual int vf27() __asm__("FUN_08fd1a18");
    virtual void notify1() __asm__("FUN_08fd1a38");
    virtual void notify2() __asm__("FUN_08fd1a54");

    void request(int id, bool start) __asm__("FUN_08fd17f0");

private:
    CSGBluetoothDeviceClientBaseBroker *m_broker;
    int m_24;
};
