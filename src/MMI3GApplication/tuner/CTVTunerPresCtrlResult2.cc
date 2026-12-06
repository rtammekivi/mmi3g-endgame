/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CTVTunerPresCtrlV.h"

extern const CHBTraceInfo traceDiversity __asm__("d_09d08694");
extern const CHBTraceInfo traceEpgProgress __asm__("d_09d0861c");
extern const CHBTraceInfo traceNormArea __asm__("d_09d08664");
extern const char msgDiversityDisabled[] __asm__("s_09716734");
extern const char msgDiversityEnabled[] __asm__("s_0971675c");
extern const char msgEpgProgress[] __asm__("s_097167d4");
extern const char msgNormArea[] __asm__("s_09716784");

class CTVTunerPresCtrl : public CTVTunerPresCtrlV {
public:
    void diversity() __asm__("FUN_089b3218");
    void normArea() __asm__("FUN_089b32a8");
    void epgProgress() __asm__("FUN_089b3394");

private:
    int &word(int off) { return *(int *)(m_result + off); }
    unsigned char &byte(int off) { return *(unsigned char *)(m_result + off); }
    char m_4[0x368];
    char *m_result;
};

void CTVTunerPresCtrl::diversity()
{
    CHBTrace trace(&traceDiversity);
    int state = word(0x208);
    int value = word(0xb8);
    if (state == 2) {
        if (value) {
            trace.info(msgDiversityDisabled);
            s15(+state);
        } else {
            trace.info(msgDiversityEnabled);
            s15(1);
        }
    }
}

void CTVTunerPresCtrl::normArea()
{
    CHBTrace trace(&traceNormArea);
    int state = word(0x21c);
    unsigned char value = byte(0xf8);
    if (state == 2) {
        trace.info(msgNormArea, value);
        s8(+value);
    }
}

void CTVTunerPresCtrl::epgProgress()
{
    CHBTrace trace(&traceEpgProgress);
    int state = word(0x240);
    unsigned char value = byte(0x130);
    if (state == 2) {
        trace.info(msgEpgProgress, value);
        s23(value);
    }
}
