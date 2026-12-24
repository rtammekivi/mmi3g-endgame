/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceConvB __asm__("d_09d08760");
extern const CHBTraceInfo traceConvC __asm__("d_09d08754");
extern const CHBTraceInfo traceConvE __asm__("d_09d08730");
extern const CHBTraceInfo traceConvF __asm__("d_09d08718");
extern const CHBTraceInfo traceConvJ __asm__("d_09d08778");
extern const char msgConvJ[] __asm__("s_09717cc8");
extern const CHBTraceInfo traceConvI __asm__("d_09d0873c");
extern const CHBTraceInfo traceConvH __asm__("d_09d08748");
extern const CHBTraceInfo traceConvertVideoFormat __asm__("d_09d0876c");

struct TVSel {
    int m_0;
    int m_4;
};

class CTVTunerPresCtrl {
public:
    int convertB(const int &v) __asm__("FUN_089b5e58");
    int convertC(const int &v) __asm__("FUN_089b5e90");
    int convertE(const int &v) __asm__("FUN_089b60d8");
    int convertF(const int &v) __asm__("FUN_089b6168");
    int convertG(int v) __asm__("FUN_089b2438");
    int convertJ(const int &v) __asm__("FUN_089b5d34");
    int convertK(const int &v) __asm__("FUN_089b5c88");
    int convertH(const int &v) __asm__("FUN_089b5f68");
    int convertI(const TVSel &v) __asm__("FUN_089b5ee4");
    int convertVideoFormat(const int &v) __asm__("FUN_089b5ddc");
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

int CTVTunerPresCtrl::convertE(const int &v)
{
    CHBTrace trace(&traceConvE);
    int mode = 0;
    switch (v) {
    case 0:
        mode = 1;
        break;
    case 1:
        mode = 2;
        break;
    default:
        mode = 0;
        break;
    }
    return mode;
}

int CTVTunerPresCtrl::convertF(const int &v)
{
    CHBTrace trace(&traceConvF);
    int mode = 0;
    switch (v) {
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 3;
        break;
    case 0:
        mode = 1;
        break;
    default:
        mode = 0;
        break;
    }
    return mode;
}

int CTVTunerPresCtrl::convertG(int v)
{
    int kind = 0;
    switch (v) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 9:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 23:
    case 24:
    case 25:
    case 32:
    case 35:
    case 36:
    case 37:
        kind = 1;
        break;
    case 6:
    case 8:
    case 22:
    case 33:
    case 34:
        kind = 2;
        break;
    }
    return kind;
}

int CTVTunerPresCtrl::convertH(const int &v)
{
    CHBTrace trace(&traceConvH);
    int value = v;
    int mode = 0;
    switch (value) {
    case 0:
        mode = 1;
        break;
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 3;
        break;
    case 3:
        mode = 4;
        break;
    case 4:
        mode = 6;
        break;
    case 5:
        mode = 6;
        break;
    case 6:
        mode = 7;
        break;
    default:
        mode = 0;
        break;
    }
    return mode;
}

int CTVTunerPresCtrl::convertI(const TVSel &v)
{
    CHBTrace trace(&traceConvI);
    int value = v.m_4;
    int mode = 0;
    switch (value) {
    case 0:
        mode = 1;
        break;
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 3;
        break;
    case 3:
        mode = 4;
        break;
    case 4:
        mode = 5;
        break;
    case 5:
        mode = 6;
        break;
    case 6:
        mode = 7;
        break;
    case 7:
        mode = 8;
        break;
    case 8:
        mode = 9;
        break;
    case 9:
        mode = 10;
        break;
    case 10:
        mode = 11;
        break;
    case 11:
        mode = 12;
        break;
    default:
        mode = 0;
        break;
    }
    return mode;
}

int CTVTunerPresCtrl::convertJ(const int &v)
{
    CHBTrace trace(&traceConvJ);
    int mode = 255;
    switch (v) {
    case 0:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    case 4:
        mode = 4;
        break;
    case 5:
        mode = 5;
        break;
    case 6:
        mode = 6;
        break;
    case 7:
        mode = 7;
        break;
    case 8:
        mode = 8;
        break;
    case 9:
        mode = 9;
        break;
    case 10:
        mode = 10;
        break;
    case 11:
        mode = 11;
        break;
    case 12:
        mode = 12;
        break;
    case 13:
        mode = 13;
        break;
    }
    trace.info(msgConvJ, (int)v, mode);
    return mode;
}

int CTVTunerPresCtrl::convertK(const int &v)
{
    CHBTrace trace(&traceConvJ);
    int mode = 255;
    switch (v) {
    case 0:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    case 4:
        mode = 4;
        break;
    case 5:
        mode = 255;
        break;
    case 6:
        mode = 6;
        break;
    case 7:
        mode = 7;
        break;
    case 8:
        mode = 8;
        break;
    case 9:
        mode = 9;
        break;
    case 10:
        mode = 10;
        break;
    case 11:
        mode = 11;
        break;
    case 12:
        mode = 12;
        break;
    case 13:
        mode = 13;
        break;
    }
    trace.info(msgConvJ, (int)v, mode);
    return mode;
}

int CTVTunerPresCtrl::convertVideoFormat(const int &v)
{
    CHBTrace trace(&traceConvertVideoFormat);
    int mode;
    if (v == 0)
        mode = 2;
    else if (v == 1)
        mode = 1;
    else if (v == 2)
        mode = 0;
    else
        mode = 0;
    return mode;
}
