/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CTVTunerPresCtrlV.h"

extern const CHBTraceInfo traceView __asm__("d_09d08628");
extern const char msgView[] __asm__("s_097167b0");
extern const CHBTraceInfo traceViewD __asm__("d_09d0864c");
extern const char msgViewD[] __asm__("s_09716a24");
extern const char msgViewE[] __asm__("s_09716a58");
extern const CHBTraceInfo traceViewC __asm__("d_09d085f8");

struct TVNotifier {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(void *arg);
};

struct TVEvent {
    char m_0[24];
    int m_18;
};

extern const CHBTraceInfo traceViewF __asm__("d_09d08514");
extern const char msgViewF1[] __asm__("s_097157e4");
extern const char msgViewF2[] __asm__("s_09715820");
extern const char msgViewF3[] __asm__("s_09715880");
extern const char msgViewF4[] __asm__("s_097158d0");

class CTVTunerPresCtrl : public CTVTunerPresCtrlV {
public:
    void notifyView() __asm__("FUN_089b3318");
    void notifyC() __asm__("FUN_089b3404");
    void notifyD() __asm__("FUN_089b3c34");
    void onEvent(const TVEvent &e) __asm__("FUN_089b1c18");

private:
    int convertC(const int &v) __asm__("FUN_089b5e90");
    int &word(int off) { return *(int *)(m_result + off); }
    int &own(int off) { return *(int *)((char *)this + off); }
    TVNotifier *notifier() { return (TVNotifier *)((char *)this + 0x2dc); }
    char m_4[0x368];
    char *m_result;
};

void CTVTunerPresCtrl::notifyView()
{
    CHBTrace trace(&traceView);
    int state = word(0x23c);
    int flag = word(0x12c);
    int out = 0;
    if (state == 2) {
        if (flag)
            out = state;
        else
            out = 1;
        trace.info(msgView, out);
        s20(out);
    }
}

void CTVTunerPresCtrl::notifyC()
{
    CHBTrace trace(&traceViewC);
    int state = word(0x250);
    int flag = word(0x1b8);
    if (state == 2) {
        switch (flag) {
        case 0:
            s24(1);
            break;
        case 1: {
            int out = state;
            s24(out);
            break;
        }
        }
    }
}

void CTVTunerPresCtrl::notifyD()
{
    CHBTrace trace(&traceViewD);
    int state = word(0x228);
    int in = word(0x118);
    if (state == 2) {
        int out = convertC(in);
        int sel = own(0xdc);
        trace.info(msgViewD, out, sel);
        switch (sel) {
        case 1:
            s18(out);
            break;
        case 2:
            s19(out);
            break;
        default:
            trace.info(msgViewE);
            break;
        }
    }
}

void CTVTunerPresCtrl::onEvent(const TVEvent &e)
{
    CHBTrace trace(&traceViewF);
    switch (e.m_18) {
    case 0x205:
        trace.info(msgViewF1);
        break;
    case 0x204:
        trace.warning(msgViewF2);
        trace.info(msgViewF3);
        notifier()->v8((char *)this + 0x380);
        break;
    case 0x200:
        trace.info(msgViewF4);
        trace.info(msgViewF3);
        notifier()->v8((char *)this + 0x380);
        break;
    }
}
