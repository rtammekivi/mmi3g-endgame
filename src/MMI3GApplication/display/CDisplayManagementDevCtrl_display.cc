/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CDisplayManagementDevCtrl.h"

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
int runCommand(const char *command) __asm__("FUN_08049bcc");
int lmgrShowDisplayables(const DisplayableID *ids, int count, int display) __asm__("FUN_085133f8");
int lmgrUnlockScreen(int display) __asm__("FUN_08513690");
int lmgrLockScreen(int display) __asm__("FUN_08513640");
int lmgrScreenshot(int display, const char *file) __asm__("FUN_085138a4");

extern const CHBTraceInfo traceShowDisplayable __asm__("d_09ce2364");
extern const CHBTraceInfo traceSetBrightnessOffset __asm__("d_09ce240c");
extern const CHBTraceInfo traceGetPowerState __asm__("d_09ce2418");
extern const CHBTraceInfo traceSwitchDisplay __asm__("d_09ce2424");
extern const CHBTraceInfo traceUnlockScreen __asm__("d_09ce2430");
extern const CHBTraceInfo traceLockScreen __asm__("d_09ce243c");
extern const CHBTraceInfo traceTakeScreenshot __asm__("d_09ce2448");
extern const char sFile[] __asm__("s_09595a6c");
extern const char sInvalidDisplay[] __asm__("s_09595f1c");
extern const char sContextSwitchRunning[] __asm__("s_09595d4c");
extern const char sInvalidDisplayable[] __asm__("s_09595da8");
extern const char sUndeclaredDisplay[] __asm__("s_09595d2c");
extern const char sNoMemory[] __asm__("s_09595de4");
extern const char sNoVideoManagement[] __asm__("s_09595e00");
extern const char sRequestVideoFocus[] __asm__("s_09595e60");
extern const char sNotShown[] __asm__("s_09595e8c");
extern const char sOverride[] __asm__("s_09595ed4");
extern const char sSetBrightnessOffset[] __asm__("s_09595f44");
extern const char sNoIOController[] __asm__("s_09595f70");
extern const char sNoDesiredBrightness[] __asm__("s_09595f98");
extern const char sBrightnessNotSent[] __asm__("s_09595fe4");
extern const char sPowerState[] __asm__("s_09596020");
extern const char sSwitchOff[] __asm__("s_09596040");
extern const char sSwitchOn[] __asm__("s_09596058");
extern const char sUnknownDisplayState[] __asm__("s_09596070");
extern const char sNotUnlocked[] __asm__("s_09596094");
extern const char sNotLocked[] __asm__("s_095960e4");
extern const char sScreenshot[] __asm__("s_09596130");
extern const char sInvalidScreenshot[] __asm__("s_09596168");
extern const char sScreenshotFile[] __asm__("s_0959619c");
extern const char sNoScreenshot[] __asm__("s_095961b8");
extern const char sCopyCommand[] __asm__("s_095961f0");
extern const char sNotCopied[] __asm__("s_09596214");
extern const char sDeleteCommand[] __asm__("s_09596248");
extern const char sNotDeleted[] __asm__("s_09596268");
extern const char sScreenshotSaved[] __asm__("s_09596298");

static inline int isOutOfRange(DisplayableID id)
{
    return id == DISPLAYABLE_INVALID || id == DISPLAYABLE_LAST_ELEMENT;
}

void CDisplayManagementDevCtrl::requestShowDisplayable(const DisplayableID &id, const int &display)
{
    CHBTrace trace(&traceShowDisplayable);
    if (m_switch.m_active) {
        trace.error(sContextSwitchRunning, display);
        requestFailed(REQUEST_SHOW_DISPLAYABLE);
        return;
    }
    if (isOutOfRange(id) || id == DISPLAYABLE_RESERVED) {
        if (trace.isEnabled(64))
            trace.debug(sInvalidDisplayable, displayableName(id), id, display);
        requestFailed(REQUEST_SHOW_DISPLAYABLE);
        return;
    }
    if (display != 0) {
        trace.error(sUndeclaredDisplay, display);
        requestFailed(REQUEST_SHOW_DISPLAYABLE);
        return;
    }
    CDisplay &screen = getDisplay(display);
    DisplayableID *ids = new DisplayableID[1];
    if (!ids) {
        trace.error(sNoMemory);
        requestFailed(REQUEST_SHOW_DISPLAYABLE);
        return;
    }
    ids[0] = id;
    int sourceID = mapVideoSource(id);
    unsigned char source = sourceID;
    int sinkID = mapVideoSink(display);
    unsigned char sink = sinkID;
    const bool external = source && sinkID;
    if (external) {
        if (!m_videoManagementAvailable) {
            trace.error(sNoVideoManagement, source, sinkID);
            requestFailed(REQUEST_SHOW_DISPLAYABLE);
        } else {
            trace.info(sRequestVideoFocus, source, sinkID);
            m_videoManagement->requestFocus(source, sink, 1);
        }
    }
    int error = lmgrShowDisplayables(ids, 1, display);
    if (error) {
        trace.error(sNotShown, displayableName(id), id, lmgrErrorNames[error]);
        requestFailed(REQUEST_SHOW_DISPLAYABLE);
    } else {
        screen.setOverride(id);
        if (trace.isEnabled(64))
            trace.debug(sOverride, displayableName(id), id, screen.getID());
    }
    delete[] ids;
}

void CDisplayManagementDevCtrl::requestSetDisplayBrightness(const int &display, const int &offset)
{
    CHBTrace trace(&traceSetBrightnessOffset);
    int percent = offset;
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_SET_BRIGHTNESS_OFFSET);
        return;
    }
    trace.info(sSetBrightnessOffset, display, percent);
    if (!m_ioControllerConnected) {
        hbCheckFailed(970, sFile, sNoIOController);
    } else {
        CLogFuncDisplayBrightness *brightness = m_ioController->getDisplayBrightness();
        if (!brightness->setDesiredBrightness(percent))
            hbCheckFailed(974, sFile, sNoDesiredBrightness);
        else if (!brightness->send())
            hbCheckFailed(975, sFile, sBrightnessNotSent);
        else
            screen.setBrightnessOffset(percent);
    }
}

void CDisplayManagementDevCtrl::requestGetDisplayPower(const int &display)
{
    CHBTrace trace(&traceGetPowerState);
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_GET_POWER_STATE);
        return;
    }
    int state = screen.getPowerState();
    trace.info(sPowerState, display, state);
    responsePowerState(screen.getID(), state);
}

void CDisplayManagementDevCtrl::requestSwitchDisplayPower(const int &display, const int &state)
{
    CHBTrace trace(&traceSwitchDisplay);
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_SWITCH_DISPLAY);
        return;
    }
    switch (state) {
    case 0:
        if (trace.isEnabled(64))
            trace.debug(sSwitchOff, screen.getID());
        m_onOff->switchDisplay(0);
        screen.setPowerState(state);
        break;
    case 1:
        if (trace.isEnabled(64))
            trace.debug(sSwitchOn, screen.getID());
        m_onOff->switchDisplay(1);
        screen.setPowerState(state);
        break;
    default:
        trace.info(sUnknownDisplayState, display);
        break;
    }
}

void CDisplayManagementDevCtrl::requestUnlockDisplay(const int &display)
{
    CHBTrace trace(&traceUnlockScreen);
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_UNLOCK_SCREEN);
        return;
    }
    int error = lmgrUnlockScreen(display);
    if (error) {
        trace.error(sNotUnlocked, screen.getID(), lmgrErrorNames[error]);
        requestFailed(REQUEST_UNLOCK_SCREEN);
    }
}

void CDisplayManagementDevCtrl::requestLockDisplay(const int &display)
{
    CHBTrace trace(&traceLockScreen);
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_LOCK_SCREEN);
        return;
    }
    int error = lmgrLockScreen(display);
    if (error) {
        trace.error(sNotLocked, screen.getID(), lmgrErrorNames[error]);
        requestFailed(REQUEST_LOCK_SCREEN);
    }
}

void CDisplayManagementDevCtrl::requestTakeScreenshot(const int &display, const CHBString &file)
{
    CHBTrace trace(&traceTakeScreenshot);
    if (getDisplay(display).getID() == -1) {
        trace.error(sInvalidDisplay, display);
        requestFailed(REQUEST_TAKE_SCREENSHOT);
        return;
    }
    trace.error(sScreenshot, display, file.c_str());
    if (display == -1 || file.isEmpty()) {
        trace.error(sInvalidScreenshot);
        requestFailed(REQUEST_TAKE_SCREENSHOT);
        return;
    }
    int error = lmgrScreenshot(display, sScreenshotFile);
    if (error) {
        trace.error(sNoScreenshot, error);
        requestFailed(REQUEST_TAKE_SCREENSHOT);
        return;
    }
    CHBString command(sCopyCommand);
    command.append(file);
    if (runCommand(command.c_str()) == -1) {
        if (trace.isEnabled(2))
            trace.critical(sNotCopied, file.c_str());
        requestFailed(REQUEST_TAKE_SCREENSHOT);
        return;
    }
    if (runCommand(sDeleteCommand) == -1) {
        if (trace.isEnabled(2))
            trace.critical(sNotDeleted);
        requestFailed(REQUEST_TAKE_SCREENSHOT);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sScreenshotSaved, display, file.c_str());
}
