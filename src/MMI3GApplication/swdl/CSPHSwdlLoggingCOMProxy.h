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
    void processNotify(CCOMInput &input) __asm__("FUN_086b63d0");
};

#endif
