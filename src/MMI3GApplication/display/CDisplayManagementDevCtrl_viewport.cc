/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementDevCtrl.h"

int lmgrSetDestinationViewport(DisplayableID id, int x, int y, int width, int height, int display) __asm__("FUN_08513750");

extern const char sInvalidDisplayable[] __asm__("s_09596314");
extern const char sInvalidDisplay[] __asm__("s_09595f1c");
extern const CHBTraceInfo traceGetDimension __asm__("d_09ce2454");
extern const char sNoDimension[] __asm__("s_09596464");
extern const char sDimension[] __asm__("s_095964b0");
extern const CHBTraceInfo traceSetPosition __asm__("d_09ce2460");
extern const char sSetPosition[] __asm__("s_095964dc");
extern const char sNoPosition[] __asm__("s_09596518");

struct LmgrDimension {
    int width;
    int height;
};
int lmgrGetDimension(DisplayableID id, LmgrDimension &size) __asm__("FUN_08513834");

void CDisplayManagementDevCtrl::requestRequestExtents(const DisplayableID &id)
{
    CHBTrace trace(&traceGetDimension);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_GET_DIMENSION);
        return;
    }
    LmgrDimension size = { 0, 0 };
    int error = lmgrGetDimension(id, size);
    if (error) {
        trace.error(sNoDimension, displayableName(id), lmgrErrorNames[error]);
        requestFailed(REQUEST_GET_DIMENSION);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sDimension, displayableName(id), size.width, size.height);
    displayable.setWidth(0, size.width);
    displayable.setHeight(0, size.height);
    responseDimension(id, size.width, size.height);
}

void CDisplayManagementDevCtrl::requestSetPosition(const DisplayableID &id, const int &display, const int &x, const int &y)
{
    CHBTrace trace(&traceSetPosition);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_SET_POSITION);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_SET_POSITION);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sSetPosition, displayableName(id), display, x, y);
    int error = lmgrSetDestinationViewport(id, x, y, -1, -1, display);
    if (error) {
        trace.error(sNoPosition, lmgrErrorNames[error]);
        requestFailed(REQUEST_SET_POSITION);
        return;
    }
    displayable.setPosition(screen.getID(), x, y);
}
