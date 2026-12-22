#ifndef CSPHSWDLSELECTIONCOMPROXY_H
#define CSPHSWDLSELECTIONCOMPROXY_H

#pragma interface

#include "CASWDLCheckedSocketStream.h"

class CSwdlSelectionMedium;
class CSwdlSelectionSource;
class CSwdlSelectionMode;
class CSwdlSelectionState;
class CSwdlSelectionResult;
class CSwdlSelectionProgress;
class CSwdlUpdateVersion;

class CSwdlelectionUpdate {
public:
    CCOMStream &write(CCOMStream &stream) const __asm__("FUN_086ba0c8");
};

class CSPHSwdlSelectionBroker {
public:
    CSPHSwdlSelectionBroker();
    virtual ~CSPHSwdlSelectionBroker();
    void notify(int id, int valid) __asm__("FUN_08728488");

private:
    int m_4[6];
};

class CSPHSwdlSelectionCOMProxy : public CSPHSwdlSelectionBroker, public CCOMPeer {
public:
    enum EMessage {
        Request1 = 0x80000001,
        Request2 = 0x80000002,
        Request3 = 0x80000003,
        Request4 = 0x80000004,
        Request5 = 0x80000005,
        Request6 = 0x80000006,
        Request7 = 0x80000007,
        Request8 = 0x80000008,
        Request10 = 0x8000000a,
        Request11 = 0x8000000b,
        Request12 = 0x8000000c,
        Request13 = 0x8000000d,
        Request14 = 0x8000000e,
        Request18 = 0x80000012,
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
        Update11 = 0xc000000b,
        Update12 = 0xc000000c,
    };

    virtual ~CSPHSwdlSelectionCOMProxy();
    void request2(const CSwdlSelectionMedium &medium, const CHBString &path) __asm__("FUN_086b8f94");
    void request3(unsigned char value) __asm__("FUN_086b90b4");
    void request7(const CSwdlSelectionMode &mode) __asm__("FUN_086b9140");
    void request10(const CHBString &name, const CSwdlSelectionState &state) __asm__("FUN_086b9250");
    void request11(unsigned id, const CHBString &text) __asm__("FUN_086b92e8");
    void request14(int id, const CSwdlSelectionResult &result) __asm__("FUN_086b9380");
    void request13(const CHBString &name, const CSwdlSelectionState &state) __asm__("FUN_086b9418");
    void request8(int id, unsigned count, const CHBString &text, int code) __asm__("FUN_086b94b0");
    void request18(const CSwdlSelectionProgress &progress, long long done, long long total, long long remaining) __asm__("FUN_086b9650");
    void request4(const CCOMStringList &names, const CCOMStringList &versions) __asm__("FUN_086b99ac");
    void request1(const CSwdlSelectionSource &source, const CHBString &path, const CCOMStringList &names) __asm__("FUN_086b9a74");
    void request12(const CCOMByteList &states, unsigned count) __asm__("FUN_086b9b38");
    void update0(const CSwdlelectionUpdate &update, const CSwdlUpdateVersion &version) __asm__("FUN_086ba130");
    void reply24(int flag) __asm__("FUN_086b6f68");
    void reply0(int flag) __asm__("FUN_08655168");
    int reply1() __asm__("FUN_086b6f9c");
    int reply6(const CHBString &text) __asm__("FUN_086b6fd8");
    void reply10(const CHBString &text) __asm__("FUN_086b7018");
    int reply2(const int &mode) __asm__("FUN_0865519c");
    int reply3(long number) __asm__("FUN_086551dc");
    void reply4() __asm__("FUN_086b704c");
    void reply17(int flag) __asm__("FUN_0865521c");
    int reply5(unsigned char value) __asm__("FUN_086b7080");
    int reply7() __asm__("FUN_08655250");
    int reply15() __asm__("FUN_086b70c0");
    void reply8() __asm__("FUN_0865528c");
    void reply22() __asm__("FUN_086b70fc");
    void reply9() __asm__("FUN_086b7130");
    void reply20() __asm__("FUN_086b7164");
    void reply11(const CHBString &text) __asm__("FUN_086b7198");
    void reply12(const CHBString &text) __asm__("FUN_086b71cc");
    void reply13(const CHBString &text) __asm__("FUN_086b7200");
    void reply14(const CHBString &text) __asm__("FUN_086b7234");
    void reply19(const CHBString &text) __asm__("FUN_086b7268");
    void reply18() __asm__("FUN_086b729c");
    int reply21(const CHBString &name, const CHBString &text, const CCOMNameList &names) __asm__("FUN_086b72d0");
    int reply23(const CHBString &text, const CCOMByteList &states, int count, long number) __asm__("FUN_0857e6e4");
    int reply25() __asm__("FUN_086b7318");
    int reply27(int count) __asm__("FUN_086b7354");
    int reply26(const CHBString &name, const CHBString &text, const CCOMNameList &names) __asm__("FUN_086b7394");
    int reply16() __asm__("FUN_086552c0");
    int reply28() __asm__("FUN_086552fc");
    int reply29() __asm__("FUN_086b73dc");
    int reply30() __asm__("FUN_086b7418");
    int reply31(const int &mode) __asm__("FUN_086b7454");
    void processRequest(CCOMInput &input) __asm__("FUN_086b9bfc");
    void processNotify(CCOMInput &input) __asm__("FUN_086b75fc");
};

#endif
