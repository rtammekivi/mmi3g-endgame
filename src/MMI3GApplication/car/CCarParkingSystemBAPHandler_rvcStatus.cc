/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceRvcStatus __asm__("d_09cfeea4");

char *resolveRvc(int handle) __asm__("FUN_091e44de");
int propByte(const void *element) __asm__("FUN_0809d03c");

class CCarParkingSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void updateRvcBrightness(const int &available);
    virtual void updateRvcContrast(const int &available);

    void sendAttribute(int id) __asm__("FUN_0915d290");

    char m_pad4[0xcc - 4];
    int m_rvcModes[3];
};

class CCarParkingSystemBAPHandler {
public:
    void updateRvcStatus(int pos) __asm__("FUN_0886f908");

    int m_pad0[4];
    CCarParkingSink *m_sink;
    int m_pad20;
    int m_handle;
};

static inline int isRecordPos(int pos, int wanted)
{
    return pos == -1 || pos == wanted;
}

void CCarParkingSystemBAPHandler::updateRvcStatus(int pos)
{
    CHBTrace trace(&traceRvcStatus);
    char *record = resolveRvc(m_handle);
    if (isRecordPos(pos, 3)) {
        if (propByte(record + 0x220) == 0)
            m_sink->updateRvcBrightness(0);
        else
            m_sink->updateRvcBrightness(1);
    }
    while (false) { }
    if (isRecordPos(pos, 4)) {
        if (propByte(record + 0x238) == 0)
            m_sink->updateRvcContrast(0);
        else
            m_sink->updateRvcContrast(1);
    }
    while (false) { }
    if (isRecordPos(pos, 5)) {
        int *modes = m_sink->m_rvcModes;
        modes[0] = ((unsigned char)propByte(record + 0x250) & 1) ? 1 : 0;
        modes[1] = ((unsigned char)propByte(record + 0x250) >> 1 & 1) ? 1 : 0;
        modes[2] = ((unsigned char)propByte(record + 0x250) >> 2 & 1) ? 1 : 0;
        m_sink->sendAttribute(0xc000000c);
    }
}
