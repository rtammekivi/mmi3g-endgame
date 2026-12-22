/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementPresCtrl.h"

extern const CHBTraceInfo traceMapDisplayable __asm__("d_09d01698");
extern const CHBTraceInfo traceMapDisplayState __asm__("d_09d0168c");
extern const char textInvalidDisplayable[] __asm__("s_096a2ba0");
extern const char textInvalidState[] __asm__("s_096a2be0");

int mapServiceDisplayable(void *, const int &displayable) __asm__("FUN_088cec34");
int mapServiceDisplayState(void *, const int &state) __asm__("FUN_088ced9c");

int mapServiceDisplayable(void *, const int &displayable)
{
    CHBTrace trace(&traceMapDisplayable);
    int result = -1;
    switch (displayable) {
    case -1:
        result = -1;
        break;
    case 0:
        result = 0;
        break;
    case 15:
        result = 15;
        break;
    case 16:
        result = 16;
        break;
    case 17:
        result = 17;
        break;
    case 18:
        result = 18;
        break;
    case 19:
        result = 19;
        break;
    case 20:
        result = 20;
        break;
    case 21:
        result = 21;
        break;
    case 22:
        result = 22;
        break;
    case 23:
        result = 23;
        break;
    case 24:
        result = 24;
        break;
    case 25:
        result = 25;
        break;
    case 26:
        result = 26;
        break;
    case 27:
        result = 27;
        break;
    case 28:
        result = 28;
        break;
    case 29:
        result = 29;
        break;
    case 30:
        result = 30;
        break;
    case 31:
        result = 31;
        break;
    case 32:
        result = 32;
        break;
    case 33:
        result = 33;
        break;
    default:
        trace.error(textInvalidDisplayable, displayable);
        break;
    }
    return result;
}

int mapServiceDisplayState(void *, const int &state)
{
    CHBTrace trace(&traceMapDisplayState);
    int result = -1;
    switch (state) {
    case -1:
        break;
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    default:
        trace.error(textInvalidState, state);
        break;
    }
    return result;
}
