#ifndef CSPHSWDLPROGRESSCOMPROXY_H
#define CSPHSWDLPROGRESSCOMPROXY_H

#pragma interface

#include "CASWDLCheckedSocketStream.h"

class CSwdlProgressPhase;
class CSwdlProgressStep;
class CSwdlUpdateVersion;

class CSwdlrogressUpdate {
public:
    CCOMStream &write(CCOMStream &stream) const __asm__("FUN_086baf64");
};

class CSPHSwdlProgressBroker {
public:
    CSPHSwdlProgressBroker();
    virtual ~CSPHSwdlProgressBroker();
    void notify(int id, int valid) __asm__("FUN_0872575c");

private:
    int m_4[6];
};

class CSPHSwdlProgressCOMProxy : public CSPHSwdlProgressBroker, public CCOMPeer {
public:
    enum EMessage {
        Request0 = 0x80000000,
        Request1 = 0x80000001,
        Request2 = 0x80000002,
        Request3 = 0x80000003,
        Update0 = 0xc0000000,
        Update1 = 0xc0000001,
        Update2 = 0xc0000002,
        Update3 = 0xc0000003,
        Update4 = 0xc0000004,
        Update5 = 0xc0000005,
    };

    virtual ~CSPHSwdlProgressCOMProxy();
    void request0(int current, int total, unsigned char percent, const CHBString &text) __asm__("FUN_086bab34");
    void request1(const CSwdlProgressPhase &phase, bool finished, const CHBString &text) __asm__("FUN_086babe8");
    void request2(const CSwdlProgressStep &step, const CHBString &device, bool finished, int current, int total, const CHBString &text) __asm__("FUN_086bac98");
    void request3(const CSwdlProgressStep &step, const CHBString &text) __asm__("FUN_086bad64");
    void update1(const CSwdlrogressUpdate &update, const CSwdlUpdateVersion &version) __asm__("FUN_086bafcc");
    void reply0(const CHBString &text) __asm__("FUN_086ba388");
    void reply1(const int &step, const CHBString &text, const int &result) __asm__("FUN_086ba3bc");
    void processRequest(CCOMInput &input) __asm__("FUN_086ba6b4");
    void processNotify(CCOMInput &input) __asm__("FUN_086ba540");
};

#endif
