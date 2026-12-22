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
    void processNotify(CCOMInput &input) __asm__("FUN_086bb670");
};

#endif
