/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementDevCtrl.h"

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char sFile[] __asm__("s_09595a6c");
extern const char sInvalidDisplayable[] __asm__("s_09596314");
extern const char sInvalidDisplay[] __asm__("s_09595f1c");
extern const char sNoVideoManagement[] __asm__("s_0959638c");
extern const CHBTraceInfo traceSetBrightness __asm__("d_09ce2400");
extern const CHBTraceInfo traceGetBrightness __asm__("d_09ce23f4");
extern const char sSetBrightness[] __asm__("s_09596404");
extern const char sGetBrightness[] __asm__("s_09596434");
extern const CHBTraceInfo traceSetContrast __asm__("d_09ce23e8");
extern const CHBTraceInfo traceGetContrast __asm__("d_09ce23dc");
extern const char sGetContrast[] __asm__("s_095963dc");
extern const CHBTraceInfo traceSetColor __asm__("d_09ce23d0");
extern const CHBTraceInfo traceGetColor __asm__("d_09ce23c4");
extern const char sSetColor[] __asm__("s_09596364");
extern const char sGetColor[] __asm__("s_095963b8");
extern const CHBTraceInfo traceSetTint __asm__("d_09ce23b8");
extern const CHBTraceInfo traceGetTint __asm__("d_09ce23ac");
extern const char sGetTint[] __asm__("s_09596340");

void CDisplayManagementDevCtrl::requestSetBrightness(const DisplayableID &id, const int &display, const int &value)
{
    CHBTrace trace(&traceSetBrightness);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_SET_BRIGHTNESS);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_SET_BRIGHTNESS);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sSetBrightness, displayableName(id), display, value);
    if (!m_videoManagementAvailable) {
        hbCheckFailed(1012, sFile, sNoVideoManagement);
    } else {
        unsigned char source = mapVideoSource(displayable.getID());
        int sinkID = mapVideoSink(screen.getID());
        unsigned char sink = sinkID;
        m_videoManagement->setBrightness(source, sink, value);
    }
    displayable.setBrightness(screen.getID(), value);
}

void CDisplayManagementDevCtrl::requestGetBrightness(const DisplayableID &id, const int &display)
{
    CHBTrace trace(&traceGetBrightness);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_GET_BRIGHTNESS);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_GET_BRIGHTNESS);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sGetBrightness, displayableName(id), display, displayable.getBrightness(screen.getID()));
    responseBrightness(displayable.getID(), screen.getID(), displayable.getBrightness(screen.getID()));
}

void CDisplayManagementDevCtrl::requestSetContrast(const DisplayableID &id, const int &display, const int &value)
{
    CHBTrace trace(&traceSetContrast);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_SET_CONTRAST);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_SET_CONTRAST);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sSetBrightness, displayableName(id), display, value);
    if (!m_videoManagementAvailable) {
        hbCheckFailed(1083, sFile, sNoVideoManagement);
    } else {
        unsigned char source = mapVideoSource(displayable.getID());
        int sinkID = mapVideoSink(screen.getID());
        unsigned char sink = sinkID;
        m_videoManagement->setContrast(source, sink, value);
    }
    displayable.setContrast(screen.getID(), value);
}

void CDisplayManagementDevCtrl::requestGetContrast(const DisplayableID &id, const int &display)
{
    CHBTrace trace(&traceGetContrast);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_GET_CONTRAST);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_GET_CONTRAST);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sGetContrast, displayableName(id), display, displayable.getContrast(screen.getID()));
    responseContrast(displayable.getID(), screen.getID(), displayable.getContrast(screen.getID()));
}

void CDisplayManagementDevCtrl::requestSetColor(const DisplayableID &id, const int &display, const int &value)
{
    CHBTrace trace(&traceSetColor);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_SET_COLOR);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_SET_COLOR);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sSetColor, displayableName(id), display, value);
    if (!m_videoManagementAvailable) {
        hbCheckFailed(1154, sFile, sNoVideoManagement);
    } else {
        unsigned char source = mapVideoSource(displayable.getID());
        int sinkID = mapVideoSink(screen.getID());
        unsigned char sink = sinkID;
        m_videoManagement->setColor(source, sink, value);
    }
    displayable.setColor(screen.getID(), value);
}

void CDisplayManagementDevCtrl::requestGetColor(const DisplayableID &id, const int &display)
{
    CHBTrace trace(&traceGetColor);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_GET_COLOR);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_GET_COLOR);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sGetColor, displayableName(id), display, displayable.getColor(screen.getID()));
    responseColor(displayable.getID(), screen.getID(), displayable.getColor(screen.getID()));
}

void CDisplayManagementDevCtrl::requestSetTint(const DisplayableID &id, const int &display, const int &value)
{
    CHBTrace trace(&traceSetTint);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_SET_TINT);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_SET_TINT);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sSetColor, displayableName(id), display, value);
    if (!m_videoManagementAvailable) {
        hbCheckFailed(1225, sFile, sNoVideoManagement);
    } else {
        unsigned char source = mapVideoSource(displayable.getID());
        int sinkID = mapVideoSink(screen.getID());
        unsigned char sink = sinkID;
        m_videoManagement->setTint(source, sink, value);
    }
    displayable.setTint(screen.getID(), value);
}

void CDisplayManagementDevCtrl::requestGetTint(const DisplayableID &id, const int &display)
{
    CHBTrace trace(&traceGetTint);
    CDisplayable &displayable = getDisplayable(id);
    if (displayable.getID() == -1) {
        trace.error(sInvalidDisplayable, id);
        requestFailed(REQUEST_GET_TINT);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_GET_TINT);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sGetTint, displayableName(id), display, displayable.getTint(screen.getID()));
    responseTint(displayable.getID(), screen.getID(), displayable.getTint(screen.getID()));
}
