#pragma interface

#include "CHBClientBase.h"

class CHBClient_09136e8c;
class CHBString;
struct CBluetoothServiceRequest;

class CSPHBluetoothClientBaseBroker {
public:
    static CSPHBluetoothClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_09135d8c");
    void detach(CHBClient_09136e8c *client) __asm__("FUN_09135e5c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_09135dec");
    void request(int id, CHBClient_09136e8c *client) __asm__("FUN_09135e34");
    void cancel(int id, CHBClient_09136e8c *client) __asm__("FUN_09135e48");
};

class CHBClient_09136e8c {
public:
    CHBClient_09136e8c();
    virtual ~CHBClient_09136e8c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHBluetoothClientBase : public CHBClient_09136e8c, public CHBListener_093d4d2c {
public:
    CSPHBluetoothClientBase(void *context);
    virtual ~CSPHBluetoothClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09133924");
    virtual int vf3() __asm__("FUN_0913357c");
    virtual int vf4() __asm__("FUN_09133590");
    virtual int vf5() __asm__("FUN_091335a4");
    virtual int vf6() __asm__("FUN_091335b8");
    virtual int vf7() __asm__("FUN_091335cc");
    virtual int vf8() __asm__("FUN_091335e0");
    virtual int vf9() __asm__("FUN_091335f4");
    virtual int vf10() __asm__("FUN_09133608");
    virtual int vf11() __asm__("FUN_0913361c");
    virtual void serviceRequested(const CBluetoothServiceRequest &request) __asm__("FUN_09133630");
    virtual int vf13() __asm__("FUN_09133644");
    virtual int vf14() __asm__("FUN_09133658");
    virtual int vf15() __asm__("FUN_0913366c");
    virtual int vf16() __asm__("FUN_09133680");
    virtual int vf17() __asm__("FUN_09133694");
    virtual void responseConnect(const CHBString &address, const CHBString &name, const int &service, const int &result) __asm__("FUN_091336a8");
    virtual int vf19() __asm__("FUN_091336bc");
    virtual int vf20() __asm__("FUN_091336d0");
    virtual int vf21() __asm__("FUN_091336e4");
    virtual void responseDisconnect(const CHBString &address, const int &service, const int &result) __asm__("FUN_091336f8");
    virtual int vf23() __asm__("FUN_0913370c");
    virtual int vf24() __asm__("FUN_09133720");
    virtual int vf25() __asm__("FUN_09133734");
    virtual int vf26() __asm__("FUN_09133748");
    virtual int vf27() __asm__("FUN_0913375c");
    virtual int vf28() __asm__("FUN_09133770");
    virtual int vf29() __asm__("FUN_09133784");
    virtual int vf30() __asm__("FUN_09133798");
    virtual int vf31() __asm__("FUN_091337ac");
    virtual int vf32() __asm__("FUN_091337c0");
    virtual int vf33() __asm__("FUN_091337d4");
    virtual int vf34() __asm__("FUN_091337e8");
    virtual int vf35() __asm__("FUN_091337fc");
    virtual int vf36() __asm__("FUN_09133810");
    virtual int vf37() __asm__("FUN_09133824");
    virtual int vf38() __asm__("FUN_09133838");
    virtual int vf39() __asm__("FUN_0913384c");
    virtual int vf40() __asm__("FUN_09133860");
    virtual int vf41() __asm__("FUN_09133874");
    virtual int vf42() __asm__("FUN_09133888");
    virtual void responseAcceptIncoming(const int &result) __asm__("FUN_0913389c");
    virtual int vf44() __asm__("FUN_091338b0");
    virtual int vf45() __asm__("FUN_091338c4");
    virtual int vf46() __asm__("FUN_091338d8");
    virtual void notify1() __asm__("FUN_091338f8");
    virtual void notify2() __asm__("FUN_09133914");

    void request(int id, bool start) __asm__("FUN_09133534");
    int connect(const CHBString &address, const int &service) __asm__("FUN_0895f12c");
    int disconnect(const CHBString &address, const int &service) __asm__("FUN_0895f170");
    int respond(const CHBString &address, const int &service, bool accepted) __asm__("FUN_0895f1b4");

private:
    CSPHBluetoothClientBaseBroker *m_broker;
    int m_24;
};
