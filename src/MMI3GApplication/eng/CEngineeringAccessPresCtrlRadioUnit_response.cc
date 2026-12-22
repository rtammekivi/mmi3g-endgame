/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CEngineeringAccessPresCtrlRadioUnit.h"

extern const CHBTraceInfo traceProcessResponse __asm__("d_09d04c24");
extern const char sCHBLogDevRemoteAccessDeviceInfo[] __asm__("s_096e3d08");
extern const char sCHBLogDevRemoteAccessGetVersion[] __asm__("s_096e3d2c");
extern const char sCHBLogDevRemoteAccessInicVersion[] __asm__("s_096e3d50");
extern const char sCHBLogDevRemoteAccessDabVersion[] __asm__("s_096e3d74");
extern const char sCHBLogDevRemoteAccessDaVersion[] __asm__("s_096e3d98");
extern const char sDAVersion[] __asm__("s_096e3dbc");
extern const char sNotReady[] __asm__("s_096e3dcc");
extern const char sError[] __asm__("s_096e3c34");
extern const char sCHBLogDevRemoteAccessAtmegaVersion[] __asm__("s_096e3ddc");
extern const char sAtmegaVersion[] __asm__("s_096e3e04");
extern const char sCHBLogDevRemoteAccessFanSpeed[] __asm__("s_096e3e18");
extern const char sFanSpeed[] __asm__("s_096e3e38");
extern const char sCHBLogDevRemoteAccessFotTemperature[] __asm__("s_096e3e44");
extern const char sFotTemperature[] __asm__("s_096e3e6c");
extern const char sCHBLogDevRemoteAccessAmplifierTemperature[] __asm__("s_096e3e80");
extern const char sAmplifierTemperature[] __asm__("s_096e3eac");
extern const char sCHBLogDevRemoteAccessFotTemperatureMax[] __asm__("s_096e3ec4");
extern const char sFotTemperatureMax[] __asm__("s_096e3ef0");
extern const char sCHBLogDevRemoteAccessAmplifierTemperatureMax[] __asm__("s_096e3f08");
extern const char sAmplifierTemperatureMax[] __asm__("s_096e3f38");
extern const char sCHBLogDevRemoteAccessVcc[] __asm__("s_096e3f54");
extern const char sVoltage[] __asm__("s_096e3f70");
extern const char sCHBLogDevRemoteAccessAntenneCurrent1[] __asm__("s_096e3f7c");
extern const char sAntenneCurrent1[] __asm__("s_096e3fa4");
extern const char sCHBLogDevRemoteAccessAntenneCurrent2[] __asm__("s_096e3fb8");
extern const char sAntenneCurrent2[] __asm__("s_096e3fe0");
extern const char sCHBLogDevRemoteAccessDbmAntenneCurrent1[] __asm__("s_096e3ff4");
extern const char sTmpDbmAntenneCurrent1[] __asm__("s_096e4020");
extern const char sCHBLogDevRemoteAccessTestSirius[] __asm__("s_096e403c");
extern const char sMode[] __asm__("s_096e4060");
extern const char sNotInTheSwitchFunctionId[] __asm__("s_096e4068");

extern const char sEmpty[] __asm__("d_096e3dd8");

void CEngineeringAccessPresCtrlRadioUnit::processResponse(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error)
{
    CHBTrace trace(&traceProcessResponse);
    switch (event.m_functionId) {
    case 0x4e1:
        trace.info(sCHBLogDevRemoteAccessDeviceInfo);
        sendDeviceInfo(event, error);
        break;
    case 0xe00:
        trace.info(sCHBLogDevRemoteAccessGetVersion);
        sendVersion(event, error);
        break;
    case 0xf33:
        trace.info(sCHBLogDevRemoteAccessInicVersion);
        sendInicVersion(event, error);
        break;
    case 0xf34:
        trace.info(sCHBLogDevRemoteAccessDabVersion);
        sendDabVersion(event, error);
        break;
    case 0xf31:
        trace.info(sCHBLogDevRemoteAccessDaVersion);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessRawVersion *version = m_remoteAccess->daVersion();
            if (version->m_value.isInitialized() && version->m_value.isUpToDate()) {
                CHBString text;
                char data[11];
                version->m_value.get().read(data, 10);
                data[10] = 0;
                text = data;
                if (trace.isEnabled(64))
                    trace.debug(sDAVersion, text.c_str());
                m_listener->responseReadString(1, 0x2000b, text, ENG_OK);
            } else {
                m_listener->responseReadString(1, 0x2000b, sNotReady, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadString(1, 0x2000b, sEmpty, error);
        }
        break;
    case 0xf32:
        trace.info(sCHBLogDevRemoteAccessAtmegaVersion);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessRawVersion *version = m_remoteAccess->atmegaVersion();
            if (version->m_value.isInitialized() && version->m_value.isUpToDate()) {
                CHBString text;
                char data[21];
                version->m_value.get().read(data, 20);
                data[20] = 0;
                text = data;
                if (trace.isEnabled(64))
                    trace.debug(sAtmegaVersion, text.c_str());
                m_listener->responseReadString(1, 0x2000c, text, ENG_OK);
            } else {
                m_listener->responseReadString(1, 0x2000c, sNotReady, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadString(1, 0x2000c, sEmpty, error);
        }
        break;
    case 0xf21:
        trace.info(sCHBLogDevRemoteAccessFanSpeed);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessLevel *record = m_remoteAccess->fanSpeed();
            if (record->m_value.isInitialized() && record->m_value.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sFanSpeed, (unsigned short)record->m_value.get());
                int value = (unsigned short)record->m_value.get();
                m_listener->responseReadInt(1, 0x20003, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x20003, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x20003, -1, error);
        }
        break;
    case 0xf22:
        trace.info(sCHBLogDevRemoteAccessFotTemperature);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessTemperature *record = m_remoteAccess->fotTemperature();
            if (record->m_value.isInitialized() && record->m_value.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sFotTemperature, (signed char)record->m_value.get());
                int value = (signed char)record->m_value.get();
                m_listener->responseReadInt(1, 0x20004, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x20004, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x20004, -1, error);
        }
        break;
    case 0xf23:
        trace.info(sCHBLogDevRemoteAccessAmplifierTemperature);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessTemperature *record = m_remoteAccess->amplifierTemperature();
            if (record->m_value.isInitialized() && record->m_value.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sAmplifierTemperature, (signed char)record->m_value.get());
                int value = (signed char)record->m_value.get();
                m_listener->responseReadInt(1, 0x20005, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x20005, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x20005, -1, error);
        }
        break;
    case 0xf24:
        trace.info(sCHBLogDevRemoteAccessFotTemperatureMax);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessTemperature *record = m_remoteAccess->fotTemperatureMax();
            if (record->m_value.isInitialized() && record->m_value.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sFotTemperatureMax, (signed char)record->m_value.get());
                int value = (signed char)record->m_value.get();
                m_listener->responseReadInt(1, 0x20006, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x20006, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x20006, -1, error);
        }
        break;
    case 0xf25:
        trace.info(sCHBLogDevRemoteAccessAmplifierTemperatureMax);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessTemperature *record = m_remoteAccess->amplifierTemperatureMax();
            if (record->m_value.isInitialized() && record->m_value.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sAmplifierTemperatureMax, (signed char)record->m_value.get());
                int value = (signed char)record->m_value.get();
                m_listener->responseReadInt(1, 0x20007, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x20007, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x20007, -1, error);
        }
        break;
    case 0xf26:
        trace.info(sCHBLogDevRemoteAccessVcc);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessLevel *record = m_remoteAccess->vcc();
            if (record->m_value.isInitialized() && record->m_value.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sVoltage, (unsigned short)record->m_value.get());
                int value = (unsigned short)record->m_value.get();
                m_listener->responseReadInt(1, 0x20010, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x20010, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x20010, -1, error);
        }
        break;
    case 0xf27:
        trace.info(sCHBLogDevRemoteAccessAntenneCurrent1);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessLevel *record = m_remoteAccess->antennaCurrent1();
            if (record->m_value.isInitialized() && record->m_value.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sAntenneCurrent1, (unsigned short)record->m_value.get());
                int value = (unsigned short)record->m_value.get();
                m_listener->responseReadInt(1, 0x20011, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x20011, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x20011, -1, error);
        }
        break;
    case 0xf28:
        trace.info(sCHBLogDevRemoteAccessAntenneCurrent2);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessLevel *record = m_remoteAccess->antennaCurrent2();
            if (record->m_value.isInitialized() && record->m_value.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sAntenneCurrent2, (unsigned short)record->m_value.get());
                int value = (unsigned short)record->m_value.get();
                m_listener->responseReadInt(1, 0x20012, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x20012, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x20012, -1, error);
        }
        break;
    case 0xf29:
        trace.info(sCHBLogDevRemoteAccessDbmAntenneCurrent1);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessLevel *record = m_remoteAccess->dabAntennaCurrent1();
            if (record->m_value.isInitialized() && record->m_value.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sTmpDbmAntenneCurrent1, (unsigned short)record->m_value.get());
                int value = (unsigned short)record->m_value.get();
                m_listener->responseReadInt(1, 0x20013, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x20013, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x20007, -1, error);
        }
        break;
    case 0xf50:
        trace.info(sCHBLogDevRemoteAccessTestSirius);
        if (error == 0 && m_remoteAccess != 0) {
            CRemoteAccessSiriusMode *record = m_remoteAccess->siriusMode();
            if (record->m_mode.isInitialized() && record->m_mode.isUpToDate()) {
                if (trace.isEnabled(64))
                    trace.debug(sMode, (unsigned char)record->m_mode.get());
                int value = (unsigned char)record->m_mode.get();
                m_listener->responseReadInt(1, 0x2000f, value, ENG_OK);
            } else {
                m_listener->responseReadInt(1, 0x2000f, -1, 6);
            }
        } else {
            trace.info(sError, error);
            m_listener->responseReadInt(1, 0x2000f, -1, error);
        }
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sNotInTheSwitchFunctionId, event.m_functionId);
        break;
    }
}
