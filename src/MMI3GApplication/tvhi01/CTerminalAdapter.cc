/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CTVTerminalModeC1Ev=0x08424b64 _ZN11CTVKeyPressC1Ev=0x08474888 _ZN13CTVKeyCommandC1Ev=0x084748a6 */
#include "CTVHI01Adapter.h"

extern const CHBTraceInfo traceRequest __asm__("d_09d7805c");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d78050");
extern const char msgSetKeyPress[] __asm__("s_0994e7c0");
extern const char msgTerminalModeStatus[] __asm__("s_0994e8a8");
extern const char msgTerminalModeError[] __asm__("s_0994e904");
extern const char msgTerminalModeUnhandled[] __asm__("s_0994e944");
extern const char msgKeyPanelStatus[] __asm__("s_0994e988");
extern const char msgKeyPanelError[] __asm__("s_0994e9dc");
extern const char msgKeyPanelUnhandled[] __asm__("s_0994ea1c");
extern const char msgKeyPressStatus[] __asm__("s_0994ea64");
extern const char msgKeyPressError[] __asm__("s_0994eac0");
extern const char msgKeyPressUnhandled[] __asm__("s_0994eafc");
extern const char msgDDATurnStatus[] __asm__("s_0994eb3c");
extern const char msgDDATurnError[] __asm__("s_0994eb98");
extern const char msgDDATurnUnhandled[] __asm__("s_0994ebd0");
extern const char msgPresetPanelStatus[] __asm__("s_0994ec10");
extern const char msgPresetPanelError[] __asm__("s_0994ec70");
extern const char msgPresetPanelUnhandled[] __asm__("s_0994ecb8");

class CTVTerminalModeProperty : public CTVProperty {
public:
    CTVByteParameter m_status;
    CTVByteParameter m_screenMode;
};

class CTVKeyPressProperty : public CTVProperty {
public:
    int setPanel(int panel) __asm__("FUN_08fa8454");
    int setKey(unsigned char key) __asm__("FUN_08fa84a0");
    int setKeyEvent(int event) __asm__("FUN_08fa84ec");

    CTVByteParameter m_panel;
    CTVByteParameter m_key;
    CTVByteParameter m_event;
};

class CTVDDATurnProperty : public CTVProperty {
public:
    CTVByteParameter m_panel;
    CTVByteParameter m_key;
    CTVSignedByteParameter m_steps;
};

class CTerminalAdapter : public CTVHI01Adapter {
public:
    void requestSetTVKeyPress(const CTVKeyPress &key) __asm__("FUN_08fa8804");
    void processEventTVTerminalMode(CTVFuncEvent *event) __asm__("FUN_08fa89d0");
    void processEventTVKeyPanelStatus(CTVFuncEvent *event) __asm__("FUN_08fa8aec");
    void processEventTVKeyPress(CTVFuncEvent *event) __asm__("FUN_08fa8bd0");
    void processEventTVDDATurn(CTVFuncEvent *event) __asm__("FUN_08fa8d10");
    void processEventTVPresetKeyPanelFBlock(CTVFuncEvent *event) __asm__("FUN_08fa8e50");

private:
    CTVTerminalModeProperty *m_terminalMode;
    CTVByteProperty *m_keyPanelStatus;
    CTVKeyPressProperty *m_keyPress;
    CTVDDATurnProperty *m_ddaTurn;
    CTVByteProperty *m_presetKeyPanel;
};

void CTerminalAdapter::requestSetTVKeyPress(const CTVKeyPress &key)
{
    CHBTrace trace(&traceRequest);
    trace.info(msgSetKeyPress, key.m_panel, key.m_key, key.m_event);
    m_keyPress->setPanel(NTVHI01Conversion::convertSGKBDIDToMOKBDID(key.m_panel));
    m_keyPress->setKey(key.m_key);
    m_keyPress->setKeyEvent(NTVHI01Conversion::convertSGKBDEVToMOKBDEV(key.m_event));
    m_keyPress->send(0);
}

void CTerminalAdapter::processEventTVTerminalMode(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgTerminalModeStatus, m_terminalMode->m_status.value(), m_terminalMode->m_screenMode.value());
        CTVTerminalMode mode;
        mode.m_status = NTVHI01Conversion::convertMOTMStatusToSGTMStatus(m_terminalMode->m_status.value());
        mode.m_screenMode = NTVHI01Conversion::convertMOScreenModeTTToSGScreenModeTT(m_terminalMode->m_screenMode.value());
        m_stub->updateTerminalMode(mode);
        m_stub->responseTerminalMode(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgTerminalModeError);
        m_stub->responseTerminalMode(0);
        break;
    default:
        trace.error(msgTerminalModeUnhandled, event->m_reason);
        break;
    }
}

void CTerminalAdapter::processEventTVKeyPanelStatus(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgKeyPanelStatus, m_keyPanelStatus->m_value.value());
        int status = NTVHI01Conversion::convertMOKeyPanelStatusToSGKeyPanelStatus(m_keyPanelStatus->m_value.value());
        m_stub->updateKeyPanelStatus(status);
        m_stub->responseKeyPanelStatus(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgKeyPanelError);
        m_stub->responseKeyPanelStatus(0);
        break;
    default:
        trace.error(msgKeyPanelUnhandled, event->m_reason);
        break;
    }
}

void CTerminalAdapter::processEventTVKeyPress(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgKeyPressStatus, m_keyPress->m_panel.value(), m_keyPress->m_key.value(), m_keyPress->m_event.value());
        CTVKeyPress key;
        key.m_panel = NTVHI01Conversion::convertMOKBDIDToSGKBDID(m_keyPress->m_panel.value());
        key.m_key = m_keyPress->m_key.value();
        key.m_event = NTVHI01Conversion::convertMOKBDEVToSGKBDEV(m_keyPress->m_event.value());
        m_stub->updateKeyPress(key);
        m_stub->responseKeyPress(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgKeyPressError);
        m_stub->responseKeyPress(0);
        break;
    default:
        trace.error(msgKeyPressUnhandled, event->m_reason);
        break;
    }
}

void CTerminalAdapter::processEventTVDDATurn(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgDDATurnStatus, m_ddaTurn->m_panel.value(), m_ddaTurn->m_key.value(), m_ddaTurn->m_steps.value());
        CTVKeyCommand turn;
        turn.m_type = NTVHI01Conversion::convertMOKBDIDToSGKBDID(m_ddaTurn->m_panel.value());
        turn.m_group = m_ddaTurn->m_key.value();
        turn.m_key = m_ddaTurn->m_steps.value();
        m_stub->updateDDATurn(turn);
        m_stub->responseDDATurn(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgDDATurnError);
        m_stub->responseDDATurn(0);
        break;
    default:
        trace.error(msgDDATurnUnhandled, event->m_reason);
        break;
    }
}

void CTerminalAdapter::processEventTVPresetKeyPanelFBlock(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgPresetPanelStatus, m_presetKeyPanel->m_value.value());
        int panel = NTVHI01Conversion::convertMOTVPresetFBlockToSGTVPresetFBlock(m_presetKeyPanel->m_value.value());
        m_stub->updatePresetKeyPanel(panel);
        m_stub->responsePresetKeyPanel(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgPresetPanelError);
        m_stub->responsePresetKeyPanel(0);
        break;
    default:
        trace.error(msgPresetPanelUnhandled, event->m_reason);
        break;
    }
}
