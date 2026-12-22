#pragma interface

#include "CHBClientBase.h"
#include "../usb/CSPUSBSDCProxy.h"

class CHBClient_089be8c8 {
public:
    CHBClient_089be8c8();
    virtual ~CHBClient_089be8c8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPUSBSDCClientBase : public CHBClient_089be8c8, public CHBListener_093d4d2c {
public:
    CSPUSBSDCClientBase(void *context);
    virtual ~CSPUSBSDCClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_089bd888");
    virtual void vf3(const CUsbSdcDeviceList &devices, const int &validity) __asm__("FUN_089bd75c");
    virtual void vf4(const int &state, const int &validity) __asm__("FUN_089bd770");
    virtual void vf5(const CUsbSdcPowerList &powerStates, const int &validity) __asm__("FUN_089bd784");
    virtual void vf6(const int &mode, const int &validity) __asm__("FUN_089bd798");
    virtual void vf7(int type) __asm__("FUN_089bd7ac");
    virtual void vf8(int result) __asm__("FUN_089bd7c0");
    virtual void vf9(int id, const int &type, const int &state, const CHBString &name, const int &vendor, int product, unsigned char mounted, unsigned char powered, unsigned char busy, int result) __asm__("FUN_089bd7d4");
    virtual void vf10(int type) __asm__("FUN_089bd7ec");
    virtual void vf11(int result) __asm__("FUN_089bd800");
    virtual void vf12(int type) __asm__("FUN_089bd814");
    virtual void vf13(const int &result) __asm__("FUN_089bd828");
    virtual void vf14(unsigned id) __asm__("FUN_089bd83c");
    virtual void notify1() __asm__("FUN_089bd85c");
    virtual void notify2() __asm__("FUN_089bd878");

    void request(int id, bool start) __asm__("FUN_089bd714");

private:
    CSPUSBSDCProxy *m_broker;
    int m_sequence;
};
