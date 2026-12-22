#ifndef CSPHSWDLDEVICEINFOCOMPROXY_H
#define CSPHSWDLDEVICEINFOCOMPROXY_H

#pragma interface

#include "CASWDLCheckedSocketStream.h"

class CSwdlDeviceInfoKind;

class CSPHSwdlDeviceInfoBroker {
public:
    CSPHSwdlDeviceInfoBroker();
    virtual ~CSPHSwdlDeviceInfoBroker();
    void notify(int id, int valid) __asm__("FUN_0871f130");

private:
    int m_4[6];
};

class CSPHSwdlDeviceInfoCOMProxy : public CSPHSwdlDeviceInfoBroker, public CCOMPeer {
public:
    enum EMessage {
        Request1 = 0x80000001,
        Request9 = 0x80000009,
        Update0 = 0xc0000000,
    };

    virtual ~CSPHSwdlDeviceInfoCOMProxy();
    void request9(const CSwdlDeviceInfoKind &kind, long device, long module, long file, unsigned done, unsigned total, const CHBString &name, const CHBString &version) __asm__("FUN_086bc398");
    void request1(const CCOMStringList &names, const CCOMNumberList &numbers, const CCOMByteList &states) __asm__("FUN_086bc8b8");
    void getInterfaceVersion() __asm__("FUN_086bb914");
    void reply10(const int &kind) __asm__("FUN_0860a0dc");
    int reply11() __asm__("FUN_0860a110");
    void reply0(unsigned char value) __asm__("FUN_086bb1c8");
    int reply1() __asm__("FUN_086bb1fc");
    int reply2() __asm__("FUN_086bb238");
    int reply14() __asm__("FUN_086bb274");
    void reply3(unsigned char value) __asm__("FUN_086bb2b0");
    int reply4() __asm__("FUN_086bb2e4");
    int reply5() __asm__("FUN_086bb320");
    int reply6() __asm__("FUN_086bb35c");
    int reply7() __asm__("FUN_086bb398");
    int reply8() __asm__("FUN_086bb3d4");
    int reply12(unsigned char value) __asm__("FUN_086bb410");
    int reply9() __asm__("FUN_086bb450");
    int reply13(unsigned short value) __asm__("FUN_086bb48c");
    int reply15() __asm__("FUN_086bb4cc");
    void processRequest(CCOMInput &input) __asm__("FUN_086bb728");
    void processNotify(CCOMInput &input) __asm__("FUN_086bb670");
};

#endif
