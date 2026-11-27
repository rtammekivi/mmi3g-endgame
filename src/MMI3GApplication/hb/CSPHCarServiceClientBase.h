#ifndef CSPHCARSERVICECLIENTBASE_H
#define CSPHCARSERVICECLIENTBASE_H

#pragma interface

#include "CHBClientBase.h"

class CHBClient_09162c38;
class CVehicleIdentificationNumber;

class CSPHCarServiceClientBaseBroker {
public:
    static CSPHCarServiceClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091622b8");
    void detach(CHBClient_09162c38 *client) __asm__("FUN_09162388");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_09162318");
    void request(int id, CHBClient_09162c38 *client) __asm__("FUN_09162360");
    void cancel(int id, CHBClient_09162c38 *client) __asm__("FUN_09162374");
};

class CHBClient_09162c38 {
public:
    CHBClient_09162c38();
    virtual ~CHBClient_09162c38();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHCarServiceClientBase : public CHBClient_09162c38, public CHBListener_093d4d2c {
public:
    CSPHCarServiceClientBase(void *context);
    virtual ~CSPHCarServiceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091605b0");
    virtual int vf3() __asm__("FUN_0916035c");
    virtual int vf4() __asm__("FUN_09160370");
    virtual void onVINUpdate(const CVehicleIdentificationNumber &vin, const int &validity) __asm__("FUN_09160384");
    virtual int vf6() __asm__("FUN_09160398");
    virtual int vf7() __asm__("FUN_091603ac");
    virtual int vf8() __asm__("FUN_091603c0");
    virtual void onClampSignalUpdate(const int &clampS, const int &validity) __asm__("FUN_091603d4");
    virtual int vf10() __asm__("FUN_091603e8");
    virtual int vf11() __asm__("FUN_091603fc");
    virtual int vf12() __asm__("FUN_09160410");
    virtual int vf13() __asm__("FUN_09160424");
    virtual int vf14() __asm__("FUN_09160438");
    virtual int vf15() __asm__("FUN_0916044c");
    virtual int vf16() __asm__("FUN_09160460");
    virtual int vf17() __asm__("FUN_09160474");
    virtual int vf18() __asm__("FUN_09160488");
    virtual int vf19() __asm__("FUN_0916049c");
    virtual int vf20() __asm__("FUN_091604b0");
    virtual int vf21() __asm__("FUN_091604c4");
    virtual int vf22() __asm__("FUN_091604d8");
    virtual int vf23() __asm__("FUN_091604ec");
    virtual int vf24() __asm__("FUN_09160500");
    virtual int vf25() __asm__("FUN_09160514");
    virtual int vf26() __asm__("FUN_09160528");
    virtual int vf27() __asm__("FUN_0916053c");
    virtual int vf28() __asm__("FUN_09160550");
    virtual int vf29() __asm__("FUN_09160564");
    virtual void notify1() __asm__("FUN_09160584");
    virtual void notify2() __asm__("FUN_091605a0");

    void request(int id, bool start) __asm__("FUN_09160314");

private:
    CSPHCarServiceClientBaseBroker *m_broker;
    int m_24;
};

#endif
