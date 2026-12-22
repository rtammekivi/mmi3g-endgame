/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 */
#include "CEngineeringAccessPresCtrlRadioUnit.h"

extern const CHBTraceInfo traceSendDabVersion __asm__("d_09d04c3c");
extern const CHBTraceInfo traceSendInicVersion __asm__("d_09d04c48");
extern const CHBTraceInfo traceSendVersion __asm__("d_09d04c54");
extern const CHBTraceInfo traceSendDeviceInfo __asm__("d_09d04c60");
extern const char sVersionMajor[] __asm__("s_096e3be0");
extern const char sMajor[] __asm__("s_096e3bf4");
extern const char sVersionMinor[] __asm__("s_096e3bfc");
extern const char sMinor[] __asm__("s_096e3c10");
extern const char sVersionBuild[] __asm__("s_096e3c18");
extern const char sBuild[] __asm__("s_096e3c2c");
extern const char sError[] __asm__("s_096e3c34");
extern const char sIsDeviceNameUpToDateIsDeviceNameInitialized[] __asm__("s_096e3c40");
extern const char sIsDeviceVarianceUpToDateIsDeviceVarianceInitialized[] __asm__("s_096e3c74");
extern const char sDeviceInfoName[] __asm__("s_096e3cb0");
extern const char sDeviceName[] __asm__("s_096e3cc8");
extern const char sDeviceInfoVariance[] __asm__("s_096e3cd8");
extern const char sDeviceVariance[] __asm__("s_096e3cf4");

char toBcd(unsigned char value) __asm__("FUN_088bcffc");

void CEngineeringAccessPresCtrlRadioUnit::sendDabVersion(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error)
{
    CHBTrace trace(&traceSendDabVersion);
    CHBList<char> buffer;
    if (error == 0 && m_remoteAccess != 0) {
        CRemoteAccessVersion *version = m_remoteAccess->dabVersion();
        if (version->m_major.isInitialized() && version->m_major.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sVersionMajor, (unsigned char)version->m_major.get());
            hbBufferAppend(&buffer, sMajor);
            hbBufferAppend(&buffer, version->m_major.get());
        }
        if (version->m_minor.isInitialized() && version->m_minor.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sVersionMinor, (unsigned char)version->m_minor.get());
            hbBufferAppend(&buffer, sMinor);
            hbBufferAppend(&buffer, version->m_minor.get());
        }
        if (version->m_build.isInitialized() && version->m_build.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sVersionBuild, (unsigned char)version->m_build.get());
            hbBufferAppend(&buffer, sBuild);
            hbBufferAppend(&buffer, version->m_build.get());
        }
        hbBufferTerminate(&buffer);
        m_listener->responseReadBuffer(1, 0x2000e, buffer, ENG_OK);
    } else {
        trace.info(sError, error);
        m_listener->responseReadBuffer(1, 0x2000e, buffer, error);
    }
}

void CEngineeringAccessPresCtrlRadioUnit::sendInicVersion(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error)
{
    CHBTrace trace(&traceSendInicVersion);
    CHBList<char> buffer;
    if (error == 0 && m_remoteAccess != 0) {
        CRemoteAccessVersion *version = m_remoteAccess->inicVersion();
        if (version->m_major.isInitialized() && version->m_major.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sVersionMajor, (unsigned char)version->m_major.get());
            hbBufferAppend(&buffer, sMajor);
            hbBufferAppend(&buffer, toBcd((unsigned char)version->m_major.get()));
        }
        if (version->m_minor.isInitialized() && version->m_minor.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sVersionMinor, (unsigned char)version->m_minor.get());
            hbBufferAppend(&buffer, sMinor);
            hbBufferAppend(&buffer, toBcd((unsigned char)version->m_minor.get()));
        }
        if (version->m_build.isInitialized() && version->m_build.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sVersionBuild, (unsigned char)version->m_build.get());
            hbBufferAppend(&buffer, sBuild);
            hbBufferAppend(&buffer, toBcd((unsigned char)version->m_build.get()));
        }
        hbBufferTerminate(&buffer);
        m_listener->responseReadBuffer(1, 0x2000d, buffer, ENG_OK);
    } else {
        trace.info(sError, error);
        m_listener->responseReadBuffer(1, 0x2000d, buffer, error);
    }
}

void CEngineeringAccessPresCtrlRadioUnit::sendVersion(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error)
{
    CHBTrace trace(&traceSendVersion);
    CHBList<char> buffer;
    if (error == 0 && m_remoteAccess != 0) {
        CRemoteAccessVersion *version = m_remoteAccess->version();
        if (version->m_major.isInitialized() && version->m_major.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sVersionMajor, (unsigned char)version->m_major.get());
            hbBufferAppend(&buffer, sMajor);
            hbBufferAppend(&buffer, version->m_major.get());
        }
        if (version->m_minor.isInitialized() && version->m_minor.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sVersionMinor, (unsigned char)version->m_minor.get());
            hbBufferAppend(&buffer, sMinor);
            hbBufferAppend(&buffer, version->m_minor.get());
        }
        if (version->m_build.isInitialized() && version->m_build.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sVersionBuild, (unsigned char)version->m_build.get());
            hbBufferAppend(&buffer, sBuild);
            hbBufferAppend(&buffer, version->m_build.get());
        }
        hbBufferTerminate(&buffer);
        m_listener->responseReadBuffer(1, 0x20001, buffer, ENG_OK);
    } else {
        trace.info(sError, error);
        m_listener->responseReadBuffer(1, 0x20001, buffer, error);
    }
}

void CEngineeringAccessPresCtrlRadioUnit::sendDeviceInfo(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error)
{
    CHBTrace trace(&traceSendDeviceInfo);
    CHBList<char> buffer;
    if (error == 0 && m_remoteAccess != 0) {
        CRemoteAccessDeviceInfo *info = m_remoteAccess->deviceInfo();
        if (trace.isEnabled(64))
            trace.debug(sIsDeviceNameUpToDateIsDeviceNameInitialized, info->m_name.isUpToDate(), info->m_name.isInitialized());
        if (trace.isEnabled(64))
            trace.debug(sIsDeviceVarianceUpToDateIsDeviceVarianceInitialized, info->m_variance.isUpToDate(), info->m_variance.isInitialized());
        if (info->m_name.isInitialized() && info->m_name.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sDeviceInfoName, info->m_name.get().c_str());
            hbBufferAppend(&buffer, sDeviceName);
            hbBufferAppend(&buffer, info->m_name.get());
        }
        if (info->m_variance.isInitialized() && info->m_variance.isUpToDate()) {
            if (trace.isEnabled(64))
                trace.debug(sDeviceInfoVariance, info->m_variance.get().c_str());
            hbBufferAppend(&buffer, sDeviceVariance);
            hbBufferAppend(&buffer, info->m_variance.get());
        }
        hbBufferTerminate(&buffer);
        m_listener->responseReadBuffer(1, 0x20000, buffer, ENG_OK);
    } else {
        trace.info(sError, error);
        m_listener->responseReadBuffer(1, 0x20000, buffer, error);
    }
}
