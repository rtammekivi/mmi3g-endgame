/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementDevCtrl.h"

int lmgrSetOpacity(DisplayableID id, int opacity, int display) __asm__("FUN_085136e0");

extern int mapScrolling __asm__("d_09a38390");
extern const CHBTraceInfo traceSetOpacity __asm__("d_09ce2478");
extern const char sInvalidDisplayable[] __asm__("s_09596314");
extern const char sInvalidDisplay[] __asm__("s_09595f1c");
extern const char sScrollOpacity[] __asm__("s_09596558");
extern const char sRegularOpacity[] __asm__("s_09596598");
extern const char sSetOpacity[] __asm__("s_095965f0");
extern const char sNoOpacity[] __asm__("s_0959662c");

void CDisplayManagementDevCtrl::requestSetOpacity(const DisplayableID &id, const int &display, const int &opacity)
{
    CHBTrace trace(&traceSetOpacity);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_SET_OPACITY);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_SET_OPACITY);
        return;
    }
    if (mapScrolling &&
        (id == DISPLAYABLE_MAP_INTERSECTION_VIEW || id == DISPLAYABLE_MAP_3D_INTERSECTION_VIEW ||
         id == DISPLAYABLE_MAP_JUNCTION_VIEW)) {
        trace.info(sScrollOpacity);
        int y = 10;
        int x = 9 - (100 - opacity) * 3;
        requestSetPosition(id, display, x, y);
    } else {
        trace.info(sRegularOpacity, mapScrolling);
    }
    int oldOpacity = displayable.getOpacity(screen.getID());
    displayable.setOpacity(screen.getID(), opacity);
    int newOpacity = displayable.getOpacity(screen.getID());
    if (trace.isEnabled(64))
        trace.debug(sSetOpacity, displayableName(id), display, opacity, newOpacity);
    int error = lmgrSetOpacity(id, newOpacity, display);
    if (error) {
        trace.error(sNoOpacity, lmgrErrorNames[error]);
        requestFailed(REQUEST_SET_OPACITY);
        displayable.restoreOpacity(screen.getID(), oldOpacity);
        return;
    }
}
