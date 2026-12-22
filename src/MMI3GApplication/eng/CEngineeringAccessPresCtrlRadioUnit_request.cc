/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 */
#include "CEngineeringAccessPresCtrlRadioUnit.h"

extern const CHBTraceInfo traceRequestReadString __asm__("d_09d04ca8");
extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d04cb4");
extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d04cc0");
extern const char sRequestReadStringKey[] __asm__("s_096e41fc");
extern const char sNoAccess[] __asm__("s_096e4240");
extern const char sDa710VersionRadioUnitIsLogDevNotZero[] __asm__("s_096e424c");
extern const char sSendGet[] __asm__("s_096e4298");
extern const char sAtmegaVersionRadioUnit[] __asm__("s_096e42a4");
extern const char sRequestReadStringInvalidKey[] __asm__("s_096e42c0");
extern const char sInvalidKey[] __asm__("s_096e4304");
extern const char sRequestReadBufferKey[] __asm__("s_096e4310");
extern const char sSwVersionRadioUnit[] __asm__("s_096e4354");
extern const char sNotAvailable[] __asm__("s_096e436c");
extern const char sNoLogDevRemoteAccess[] __asm__("s_096e437c");
extern const char sInRuAvailable[] __asm__("s_096e4394");
extern const char sSwPoolVersionRadioUnit[] __asm__("s_096e43a4");
extern const char sInicVersionRadioUnit[] __asm__("s_096e43c0");
extern const char sDabSiriusVersionRadioUnit[] __asm__("s_096e43d8");
extern const char sRequestReadBufferInvalidKey[] __asm__("s_096e43f8");
extern const char sRequestReadIntKey[] __asm__("s_096e443c");
extern const char sFanSpeedRadioUnit[] __asm__("s_096e447c");
extern const char sFotTempRadioUnit[] __asm__("s_096e4494");
extern const char sAmpTempRadioUnit[] __asm__("s_096e44a8");
extern const char sFotTempMaxRadioUnit[] __asm__("s_096e44bc");
extern const char sAmpTempMaxRadioUnit[] __asm__("s_096e44d4");
extern const char sVccRadioUnit[] __asm__("s_096e44ec");
extern const char sAntenneCurrent1RadioUnit[] __asm__("s_096e44fc");
extern const char sAntenneCurrent2RadioUnit[] __asm__("s_096e451c");
extern const char sDbmAntenneCurrent1RadioUnit[] __asm__("s_096e453c");
extern const char sRemoteAccessSiriusMode[] __asm__("s_096e3b54");
extern const char sRequestReadIntInvalidKey[] __asm__("s_096e4560");

int requestDeviceInfo(CRemoteAccessRecord *record) __asm__("FUN_09213f64");
int requestSoftwareVersion(CRemoteAccessRecord *record) __asm__("FUN_09214458");
int requestInicVersion(CRemoteAccessRecord *record) __asm__("FUN_09215ed0");
int requestDabVersion(CRemoteAccessRecord *record) __asm__("FUN_09216184");

void CEngineeringAccessPresCtrlRadioUnit::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    trace.info(sRequestReadStringKey, key);
    CHBString noAccess(sNoAccess);
    m_60 = 0;
    findRemoteAccess();
    switch (key) {
    case 0x2000b:
        trace.info(sDa710VersionRadioUnitIsLogDevNotZero, m_remoteAccess != 0, m_connected);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->daVersion()->finish(1);
        } else {
            m_listener->responseReadString(1, key, noAccess, 6);
        }
        break;
    case 0x2000c:
        trace.info(sAtmegaVersionRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->atmegaVersion()->finish(1);
        } else {
            m_listener->responseReadString(1, key, noAccess, 6);
        }
        break;
    default:
        trace.info(sRequestReadStringInvalidKey);
        m_listener->responseReadString(1, key, sInvalidKey, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlRadioUnit::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    trace.info(sRequestReadBufferKey, key);
    CHBList<char> buffer;
    m_60 = 0;
    findRemoteAccess();
    switch (key) {
    case 0x20000:
        trace.info(sSwVersionRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            requestDeviceInfo(m_remoteAccess->deviceInfo());
            m_remoteAccess->deviceInfo()->get();
        } else {
            trace.info(sNotAvailable);
            hbBufferAppend(&buffer, sNoLogDevRemoteAccess);
            hbBufferAppend(&buffer, sInRuAvailable);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, key, buffer, 6);
        }
        break;
    case 0x20001:
        trace.info(sSwPoolVersionRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            requestSoftwareVersion(m_remoteAccess->version());
            m_remoteAccess->version()->get();
        } else {
            trace.info(sNotAvailable);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, key, buffer, 6);
        }
        break;
    case 0x2000d:
        trace.info(sInicVersionRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            requestInicVersion(m_remoteAccess->inicVersion());
            m_remoteAccess->inicVersion()->get();
        } else {
            trace.info(sNotAvailable);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, key, buffer, 6);
        }
        break;
    case 0x2000e:
        trace.info(sDabSiriusVersionRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            requestDabVersion(m_remoteAccess->dabVersion());
            m_remoteAccess->dabVersion()->get();
        } else {
            trace.info(sNotAvailable);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
            hbBufferAppend(&buffer, -1);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, key, buffer, 6);
        }
        break;
    default:
        trace.info(sRequestReadBufferInvalidKey);
        m_listener->responseReadBuffer(1, key, buffer, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlRadioUnit::requestReadInt(const EngKey &key)
{
    unsigned value = 0;
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    m_60 = value;
    findRemoteAccess();
    trace.info(sRequestReadIntKey, key);
    switch (key) {
    case 0x20003:
        trace.info(sFanSpeedRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->fanSpeed()->finish(1);
            return;
        }
        break;
    case 0x20004:
        trace.info(sFotTempRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->fotTemperature()->finish(1);
            return;
        }
        break;
    case 0x20005:
        trace.info(sAmpTempRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->amplifierTemperature()->finish(1);
            return;
        }
        break;
    case 0x20006:
        trace.info(sFotTempMaxRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->fotTemperatureMax()->finish(1);
            return;
        }
        break;
    case 0x20007:
        trace.info(sAmpTempMaxRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->amplifierTemperatureMax()->finish(1);
            return;
        }
        break;
    case 0x20010:
        trace.info(sVccRadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->vcc()->finish(1);
            return;
        }
        break;
    case 0x20011:
        trace.info(sAntenneCurrent1RadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->antennaCurrent1()->finish(1);
            return;
        }
        break;
    case 0x20012:
        trace.info(sAntenneCurrent2RadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->antennaCurrent2()->finish(1);
            return;
        }
        break;
    case 0x20013:
        trace.info(sDbmAntenneCurrent1RadioUnit);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->dabAntennaCurrent1()->finish(1);
            return;
        }
        break;
    case 0x2000f:
        trace.info(sRemoteAccessSiriusMode);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendGet);
            m_remoteAccess->siriusMode()->finish(1);
            return;
        }
        break;
    default:
        trace.info(sRequestReadIntInvalidKey);
        m_listener->responseReadInt(1, key, value, ENG_INVALID_KEY);
        return;
    }
    m_listener->responseReadInt(1, key, -1, 6);
}
