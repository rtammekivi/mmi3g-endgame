/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceConvB __asm__("d_09d08760");
extern const CHBTraceInfo traceConvC __asm__("d_09d08754");

class CTVTunerPresCtrl {
public:
    int convertB(const int &v) __asm__("FUN_089b5e58");
    int convertC(const int &v) __asm__("FUN_089b5e90");
};

int CTVTunerPresCtrl::convertB(const int &v)
{
    CHBTrace trace(&traceConvB);
    return (unsigned char)v;
}

int CTVTunerPresCtrl::convertC(const int &v)
{
    CHBTrace trace(&traceConvC);
    int mode = 0;
    switch (v) {
    case 0:
        mode = 1;
        break;
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 3;
        break;
    default:
        mode = 0;
        break;
    }
    return mode;
}
