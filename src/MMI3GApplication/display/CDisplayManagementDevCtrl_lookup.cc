/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementDevCtrl.h"

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char sFile[] __asm__("s_09595a6c");
extern const CHBTraceInfo traceGetDisplayable __asm__("d_09ce2394");
extern const char sDisplayableMismatch[] __asm__("s_095962d0");
extern const char sDisplayableUndeclared[] __asm__("s_095962f0");
extern const CHBTraceInfo traceGetDisplay __asm__("d_09ce2388");
extern const char sDisplayMismatch[] __asm__("s_09595d10");
extern const char sDisplayUndeclared[] __asm__("s_09595d2c");
extern const CHBTraceInfo traceGetContext __asm__("d_09ce23a0");
extern const char sContextMismatch[] __asm__("s_09596664");
extern const char sContextUndeclared[] __asm__("s_09596680");

CDisplayable &CDisplayManagementDevCtrl::getDisplayable(const int &id)
{
    CHBTrace trace(&traceGetDisplayable);
    CDisplayable &missing = m_invalidDisplayable;
    int index = m_displayables.find(id);
    if (index != -1) {
        CDisplayable &found = m_displayables.at(index);
        if (id != found.getID())
            hbCheckFailed(1638, sFile, sDisplayableMismatch);
        return found;
    }
    trace.error(sDisplayableUndeclared, id);
    return missing;
}

CDisplay &CDisplayManagementDevCtrl::getDisplay(const int &id)
{
    CHBTrace trace(&traceGetDisplay);
    CDisplay &missing = m_invalidDisplay;
    int index = m_displays.find(id);
    if (index != -1) {
        CDisplay &found = m_displays.at(index);
        if (id != found.getID())
            hbCheckFailed(1661, sFile, sDisplayMismatch);
        return found;
    }
    trace.error(sDisplayUndeclared, id);
    return missing;
}

CDisplayContext &CDisplayManagementDevCtrl::getDisplayContext(const int &id)
{
    CHBTrace trace(&traceGetContext);
    CDisplayContext &missing = m_invalidContext;
    int index = m_contexts.find(id);
    if (index != -1) {
        CDisplayContext &found = m_contexts.at(index);
        if (id != found.getID())
            hbCheckFailed(1615, sFile, sContextMismatch);
        return found;
    }
    trace.error(sContextUndeclared, id);
    return missing;
}
