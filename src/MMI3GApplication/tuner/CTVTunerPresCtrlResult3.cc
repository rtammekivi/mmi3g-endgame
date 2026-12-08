/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CTVTunerPresCtrlV.h"

extern const CHBTraceInfo traceAutostore __asm__("d_09d08598");
extern const char msgAutostoreRunning[] __asm__("s_09716898");

class CTVTunerPresCtrl : public CTVTunerPresCtrlV {
public:
    void autostoreRunning() __asm__("FUN_089b3594");

private:
    int &word(int off) { return *(int *)(m_result + off); }
    char m_4[0x368];
    char *m_result;
};

void CTVTunerPresCtrl::autostoreRunning()
{
    CHBTrace trace(&traceAutostore);
    const int &value = word(0xbc);
    if (word(0x20c) == 2) {
        int running = value != 0;
        trace.info(msgAutostoreRunning, running);
        s28(running);
    }
}
