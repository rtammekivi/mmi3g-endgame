/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceLogDevInfoEvent __asm__("d_09d0110c");
extern const char s_0969ccc4[] __asm__("s_0969ccc4");
extern const char s_0969cf04[] __asm__("s_0969cf04");
extern const char s_0969cf28[] __asm__("s_0969cf28");
extern const char s_0969cf50[] __asm__("s_0969cf50");
extern const char s_0969cf70[] __asm__("s_0969cf70");
extern const char s_0969cf90[] __asm__("s_0969cf90");
extern const char s_0969cfb8[] __asm__("s_0969cfb8");

void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

struct CHBLogDevInfoEvent {
    char m_pad0[20];
    int m_type;
    unsigned short m_pad18;
    unsigned short m_funcId;
};

class CDDPresCtrlBase {
public:
    virtual void b0();
    char m_pad4[16];
};

class CDDDisplayHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setPowerState(const int &state);
};

class CDataDisplayPresCtrl : public CDDPresCtrlBase, public CDDDisplayHandler {
public:
    void onLogDevInfoEvent(const CHBLogDevInfoEvent &evt) __asm__("FUN_088c5f90");
    void resetMembers() __asm__("FUN_088bfd2c");
    void onConnected() __asm__("FUN_088bcdfc");
    void processStatus(const CHBLogDevInfoEvent &msg) __asm__("FUN_088c5b28");
    void processError(const CHBLogDevInfoEvent &msg) __asm__("FUN_088c5788");
    void processInternalError(const CHBLogDevInfoEvent &msg) __asm__("FUN_088c5664");

    char m_pad18[0x21c - 24];
    int m_mainState;
};

void CDataDisplayPresCtrl::onLogDevInfoEvent(const CHBLogDevInfoEvent &evt)
{
    CHBTrace trace(&traceLogDevInfoEvent);
    if (m_mainState != 4 && trace.isEnabled(32))
        traceNotice(&trace, s_0969ccc4, evt.m_type);
    switch (evt.m_type) {
    case 11:
        trace.warning(s_0969cf04);
        resetMembers();
        onConnected();
        break;
    case 12:
        trace.warning(s_0969cf28);
        setPowerState(1);
        break;
    case 1:
        trace.info(s_0969cf50);
        processStatus(evt);
        break;
    case 4:
        trace.info(s_0969cf70);
        processError(evt);
        break;
    case 14:
        trace.info(s_0969cf90);
        processInternalError(evt);
        break;
    default:
        trace.error(s_0969cfb8, evt.m_type);
        break;
    }
}
