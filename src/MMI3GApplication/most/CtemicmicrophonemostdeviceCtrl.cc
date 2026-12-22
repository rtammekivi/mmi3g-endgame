/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN29CtemicmicrophoneserviceClientC2Ev=0x089d7594 _ZTV30CtemicmicrophonemostdeviceCtrl=0x09723130 _ZN30CtemicmicrophonemostdeviceCtrlC1EPKc=0x089d825c _ZThn32_N30CtemicmicrophonemostdeviceCtrl18RespSetAudioMatrixEiRK16CtemicMostHandle=0x089d7e28 _ZThn32_N30CtemicmicrophonemostdeviceCtrl12RespGetLevelEiiii=0x089d7f70 _ZThn32_N30CtemicmicrophonemostdeviceCtrl23RespSetEchoCancellationEi=0x089d808c */
#include "CtemicmicrophonemostdeviceCtrl.h"

extern const char commandCalled[] __asm__("s_097231cc");
extern const char commandUnknown[] __asm__("s_097231fc");
extern const char echoOn[] __asm__("s_09723240");
extern const char echoOff[] __asm__("s_09723248");
extern const char noMode[] __asm__("d_09723348");
extern const char matrixReset[] __asm__("s_0972334c");
extern const char matrixSet[] __asm__("s_09723360");
extern const char modeIdle[] __asm__("s_09723250");
extern const char modeRecog[] __asm__("s_09723258");
extern const char modeHandsfree[] __asm__("s_09723264");
extern const char modeRecorder[] __asm__("s_09723274");
extern const char modeMute[] __asm__("s_09723280");
extern const char modeUser01[] __asm__("s_09723288");
extern const char modeUser02[] __asm__("s_09723294");
extern const char modeUser03[] __asm__("s_097232a0");
extern const char modeUser04[] __asm__("s_097232ac");
extern const char modeUser05[] __asm__("s_097232b8");
extern const char modeUser06[] __asm__("s_097232c4");
extern const char modeUser07[] __asm__("s_097232d0");
extern const char modeUser08[] __asm__("s_097232dc");
extern const char modeUser09[] __asm__("s_097232e8");
extern const char modeUser10[] __asm__("s_097232f4");
extern const char modeUser11[] __asm__("s_09723300");
extern const char modeUser12[] __asm__("s_0972330c");
extern const char modeUser13[] __asm__("s_09723318");
extern const char modeUser14[] __asm__("s_09723324");
extern const char modeUser15[] __asm__("s_09723330");
extern const char modeUser16[] __asm__("s_0972333c");

int CtemicmicrophonemostdeviceCtrl::onCommand(CtemicmicrophoneserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&microphoneTrace);
    trace.info(commandCalled, msg.m_functionId);
    switch (msg.m_functionId) {
    case 0x113:
        onEchoCancellation(api, msg);
        break;
    case 0xc00:
        onAudioMatrix(api, msg);
        break;
    case 0xc21:
        onLevel(api, msg);
        break;
    default:
        trace.error(commandUnknown, msg.m_functionId);
        break;
    }
    return 1;
}

void CtemicmicrophonemostdeviceCtrl::onEchoCancellation(CtemicmicrophoneserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&microphoneTrace);
    CMicrophoneAttenuationProperty &prop = m_fblock->attenuation;
    CtemicMostHandle handle(msg);
    prop.setReceiver(msg.m_sender);
    prop.setPending(0);
    prop.setOk();
    switch (msg.m_opType) {
    case 0:
    case 2:
        switch (prop.state()) {
        case 1:
            if (api->SetEchoCancellation(handle, echoOn)) {
                prop.setOpType(32);
                prop.setData(msg.m_opType);
                prop.send();
            }
            break;
        case 0:
            if (api->SetEchoCancellation(handle, echoOff)) {
                prop.setOpType(32);
                prop.setData(msg.m_opType);
                prop.send();
            }
            break;
        }
        break;
    default:
        prop.setOpType(4);
        prop.setData(msg.m_opType);
        prop.send();
        break;
    }
}

CHBString CtemicmicrophonemostdeviceCtrl::modeName(const int &mode)
{
    CHBTrace trace(&microphoneTrace);
    switch (mode) {
    case 0:
        return modeIdle;
    case 1:
    case 2:
        return modeRecog;
    case 3:
        return modeHandsfree;
    case 4:
        return modeRecorder;
    case 5:
        return modeMute;
    case 6:
        return modeUser01;
    case 7:
        return modeUser02;
    case 8:
        return modeUser03;
    case 9:
        return modeUser04;
    case 10:
        return modeUser05;
    case 11:
        return modeUser06;
    case 12:
        return modeUser07;
    case 13:
        return modeUser08;
    case 14:
        return modeUser09;
    case 15:
        return modeUser10;
    case 16:
        return modeUser11;
    case 17:
        return modeUser12;
    case 18:
        return modeUser13;
    case 19:
        return modeUser14;
    case 20:
        return modeUser15;
    case 21:
        return modeUser16;
    default:
        return noMode;
    }
}

void CtemicmicrophonemostdeviceCtrl::onAudioMatrix(CtemicmicrophoneserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&microphoneTrace);
    int result = 0;
    CtemicMostHandle handle(msg);
    CMicrophoneMatrixProperty &prop = m_fblock->matrix;
    prop.setReceiver(msg.m_sender);
    prop.setPending(0);
    prop.setOk();
    if (msg.m_opType == 8) {
        if (prop.mode() == m_mode) {
            if (prop.setMode(prop.mode()) != 1) {
                prop.setOpType(32);
                prop.setData(msg.m_opType);
            }
            prop.send();
        } else {
            if (m_mode) {
                result = api->SetAudioMatrix(handle, modeName(m_mode), matrixReset);
                if (prop.mode())
                    m_requestedMode = prop.mode();
            } else if (prop.mode()) {
                result = api->SetAudioMatrix(handle, modeName(prop.mode()), matrixSet);
            }
            if (result) {
                prop.setOpType(32);
                prop.setData(msg.m_opType);
                prop.send();
            }
        }
    } else {
        prop.setOpType(4);
        prop.setData(msg.m_opType);
        prop.send();
    }
}

void CtemicmicrophonemostdeviceCtrl::onLevel(CtemicmicrophoneserviceProxy *api, const CMostMessage &msg)
{
    CHBTrace trace(&microphoneTrace);
    CMicrophoneLevelProperty &prop = m_fblock->level;
    CtemicMostHandle handle(msg);
    prop.setReceiver(msg.m_sender);
    prop.setPending(0);
    prop.setOk();
    if (msg.m_opType == 1) {
        if (prop.position() == 0) {
            prop.setOpType(6);
            prop.setData(msg.m_opType);
            prop.send();
        } else {
            if (api->GetLevel(handle, prop.position() - 1)) {
                prop.setOpType(32);
                prop.setData(msg.m_opType);
                prop.send();
            }
        }
    } else {
        prop.setOpType(4);
        prop.setData(msg.m_opType);
        prop.send();
    }
}

int CtemicmicrophonemostdeviceCtrl::RespGetLevel(int level, int minimum, int maximum, int result)
{
    CHBTrace trace(&microphoneTrace);
    CMicrophoneLevelProperty &prop = m_fblock->level;
    if (result) {
        prop.setOpType(32);
        prop.setData(0xdead);
    } else if (prop.setPosition(prop.position()) != 1) {
        prop.setOpType(32);
        prop.setData(0xdead);
    } else if (prop.setLevel(level) != 1) {
        prop.setOpType(32);
        prop.setData(0xdead);
    } else if (prop.setMinimum(minimum) != 1) {
        prop.setOpType(32);
        prop.setData(0xdead);
    } else if (prop.setMaximum(maximum) != 1) {
        prop.setOpType(32);
        prop.setData(0xdead);
    }
    prop.send();
    return 0;
}

int CtemicmicrophonemostdeviceCtrl::RespSetEchoCancellation(int result)
{
    CHBTrace trace(&microphoneTrace);
    CMicrophoneAttenuationProperty &prop = m_fblock->attenuation;
    if (result) {
        prop.setOpType(32);
        prop.setData(0xdead);
    } else if (prop.setIndex(prop.index()) != 1) {
        prop.setOpType(32);
        prop.setData(0xdead);
    } else if (prop.setState(prop.state()) != 1) {
        prop.setOpType(32);
        prop.setData(0xdead);
    }
    prop.send();
    return 0;
}

CtemicmicrophonemostdeviceCtrl::CtemicmicrophonemostdeviceCtrl(const char *name)
    : CMostSubSystem(name), m_fblock(getMicrophoneFblock(1, this, 0)), m_requestedMode(0), m_mode(0)
{
    CHBTrace trace(&microphoneTrace);
    m_fblock->registerClient(this);
    CMicrophoneMatrixProperty &matrix = m_fblock->matrix;
    CMicrophoneLevelProperty &level = m_fblock->level;
    CMicrophoneAttenuationProperty &attenuation = m_fblock->attenuation;
    attenuation.setIndex(1);
    attenuation.setState(0);
    matrix.setMode(0);
    level.setPosition(0);
    level.setLevel(0);
    level.setMinimum(0);
    level.setMaximum(0);
    attenuation.send();
    matrix.send();
    level.send();
}

int CtemicmicrophonemostdeviceCtrl::RespSetAudioMatrix(int result, const CtemicMostHandle &handle)
{
    CHBTrace trace(&microphoneTrace);
    CtemicmicrophoneserviceProxy *api = static_cast<CtemicmicrophoneserviceProxy *>(subSystemApi(this));
    CMicrophoneMatrixProperty &prop = m_fblock->matrix;
    if (result) {
        prop.setOpType(32);
        prop.setData(0xdead);
        prop.send();
    } else {
        if (m_requestedMode) {
            m_mode = pendingState(result);
            int failed = api->SetAudioMatrix(handle, modeName(m_requestedMode), matrixSet);
            if (failed) {
                prop.setOpType(32);
                prop.setData(0xdead);
                prop.send();
            } else {
                m_requestedMode = pendingState(failed);
            }
        } else {
            m_mode = prop.mode();
            if (prop.setMode(prop.mode()) != 1) {
                prop.setOpType(32);
                prop.setData(0xdead);
            }
            prop.send();
        }
    }
    return 0;
}
