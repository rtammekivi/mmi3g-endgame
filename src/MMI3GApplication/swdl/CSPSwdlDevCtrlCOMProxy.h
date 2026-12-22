#ifndef CSPSWDLDEVCTRLCOMPROXY_H
#define CSPSWDLDEVCTRLCOMPROXY_H

#pragma interface

#include "CASWDLCheckedSocketStream.h"

class CSwdlDevCtrlKind;
class CSwdlDevCtrlState;

enum ESwdlDevCtrlResult { SwdlDevCtrlResultNone };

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
    enum EReply { Reply5 = 5 };

    virtual ~CSPSwdlDevCtrlCOMProxy();
    void request2(unsigned device, unsigned char type, unsigned char state) __asm__("FUN_086b5678");
    void request1(const CCOMStringList &names, const CCOMByteList &types, unsigned char state) __asm__("FUN_086b5d30");
    void request11(const CSwdlDevCtrlKind &kind, const CSwdlDevCtrlState &state, const CCOMStringList &names, const CCOMVersionList &versions, const CCOMVersionList &sizes) __asm__("FUN_086b5e18");
    void sendReply5(ESwdlDevCtrlResult result) __asm__("FUN_086b45a4");
    void reply5(const int &kind, int flag) __asm__("FUN_08609f48");
    void reply6(int flag) __asm__("FUN_08609f7c");
    void reply7(int flag) __asm__("FUN_08609fb0");
    int reply4() __asm__("FUN_086b3b18");
    int reply0(unsigned char value) __asm__("FUN_086b3b54");
    int reply1(unsigned char first, unsigned char second) __asm__("FUN_086b3b94");
    int reply2(unsigned char first, unsigned char second) __asm__("FUN_086b3bd8");
    int reply3(unsigned char first, unsigned char second) __asm__("FUN_086b3c1c");
    int reply8(unsigned short value) __asm__("FUN_086b3c60");
    int reply9() __asm__("FUN_086b3ca0");
    int reply10() __asm__("FUN_08609fe4");
    int reply11() __asm__("FUN_086b3cdc");
    int reply15() __asm__("FUN_086b3d18");
    void reply12(int flag) __asm__("FUN_086b3d54");
    void reply13(int flag) __asm__("FUN_086b3d88");
    void reply14() __asm__("FUN_086b3dbc");
    void reply16() __asm__("FUN_0860a020");
    void reply17() __asm__("FUN_08634edc");
    int reply18(const int &state) __asm__("FUN_086b3df0");
    int reply19(const int &state) __asm__("FUN_086b3e30");
    void reply20(int flag) __asm__("FUN_086b3e70");
    void reply21(int flag) __asm__("FUN_086b3ea4");
    void processRequest(CCOMInput &input) __asm__("FUN_086b41cc");
    void processNotify(CCOMInput &input) __asm__("FUN_086b4040");
};

#endif
