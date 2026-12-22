/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceOpacityPercentageToAbs __asm__("d_09ce273c");

class CDisplayableSettings {
public:
    static int opacityPercentageToAbs(const int &percentage) __asm__("FUN_085f0350");
};

int CDisplayableSettings::opacityPercentageToAbs(const int &percentage)
{
    CHBTrace trace(&traceOpacityPercentageToAbs);
    double opacity;
    if (percentage <= 0)
        opacity = 0.0;
    else if (percentage > 99)
        opacity = 255.0;
    else
        opacity = percentage * 2.55;
    return (int)opacity;
}
