#ifndef CSPSWDLDEVCTRLCOMPROXY_H
#define CSPSWDLDEVCTRLCOMPROXY_H

#pragma interface

#include "CASWDLCheckedSocketStream.h"

class CSwdlDevCtrlKind;
class CSwdlDevCtrlState;

class CSPSwdlDevCtrlBroker {
public:
    CSPSwdlDevCtrlBroker();
    virtual ~CSPSwdlDevCtrlBroker();
    void notify(int id, int valid) __asm__("FUN_086c08f4");

private:
    int m_4[6];
};

class CSPSwdlDevCtrlCOMProxy : public CSPSwdlDevCtrlBroker, public CCOMPeer {
public:
    enum EMessage {
        Request1 = 0x80000001,
        Request2 = 0x80000002,
        Request11 = 0x8000000b,
        Update0 = 0xc0000000,
        Update1 = 0xc0000001,
        Update2 = 0xc0000002,
        Update3 = 0xc0000003,
        Update4 = 0xc0000004,
        Update5 = 0xc0000005,
        Update6 = 0xc0000006,
        Update7 = 0xc0000007,
        Update8 = 0xc0000008,
        Update9 = 0xc0000009,
        Update10 = 0xc000000a,
    };

    virtual ~CSPSwdlDevCtrlCOMProxy();
    void request2(unsigned device, unsigned char type, unsigned char state) __asm__("FUN_086b5678");
    void request1(const CCOMStringList &names, const CCOMByteList &types, unsigned char state) __asm__("FUN_086b5d30");
    void request11(const CSwdlDevCtrlKind &kind, const CSwdlDevCtrlState &state, const CCOMStringList &names, const CCOMVersionList &versions, const CCOMVersionList &sizes) __asm__("FUN_086b5e18");
    void processNotify(CCOMInput &input) __asm__("FUN_086b4040");
};

#endif
