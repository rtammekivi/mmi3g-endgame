#ifndef CSPHSWDLLOGGINGCOMPROXY_H
#define CSPHSWDLLOGGINGCOMPROXY_H

#pragma interface

#include "CASWDLCheckedSocketStream.h"


class CSPHSwdlLoggingBroker {
public:
    CSPHSwdlLoggingBroker();
    virtual ~CSPHSwdlLoggingBroker();

private:
    int m_4[6];
};

class CSPHSwdlLoggingCOMProxy : public CSPHSwdlLoggingBroker, public CCOMPeer {
public:
    enum EMessage {
        Request2 = 0x80000002,
        Request4 = 0x80000004,
    };

    virtual ~CSPHSwdlLoggingCOMProxy();
    void request4(int id, const CHBString &device, const CHBString &module, const CHBString &version, bool success, int code) __asm__("FUN_086b69d8");
    void request2(unsigned id, const CHBString &device, const CHBString &module, unsigned version, const CHBString &name, int state, const CCOMNumberList &codes, unsigned count, unsigned long time, const CCOMNumberList &details) __asm__("FUN_086b6b74");
    void getInterfaceVersion() __asm__("FUN_086b6598");
    int reply1() __asm__("FUN_086b6118");
    int reply0(const CHBString &text) __asm__("FUN_086b6154");
    void reply2(unsigned short value) __asm__("FUN_086b6194");
    int reply3() __asm__("FUN_086b61c8");
    int reply4() __asm__("FUN_086b6204");
    int reply5(unsigned short value) __asm__("FUN_086b6240");
    void processRequest(CCOMInput &input) __asm__("FUN_086b6468");
    void processNotify(CCOMInput &input) __asm__("FUN_086b63d0");
};

#endif
