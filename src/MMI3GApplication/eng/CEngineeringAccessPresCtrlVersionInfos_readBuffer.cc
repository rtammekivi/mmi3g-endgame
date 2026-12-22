/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 _ZN13CCombiVersionC1ERKS_=0x09171030 _ZN13CCombiVersionD1Ev=0x09171050 _ZN17CDriveInformationC1ERKS_=0x08f6fc68 _ZN17CDriveInformationD1Ev=0x08f6fbb8 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CEngineeringAccessPresCtrlVersionInfos.h"

extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d04de0");
extern const char sRequestReadBufferKey[] __asm__("s_096e5db4");
extern const char sRequestCombiVersion[] __asm__("s_096e5df8");
extern const char sCreateCSPHDataDisplayProxy[] __asm__("s_096e52d8");
extern const char sDataDisplayPresCtrl[] __asm__("s_096e52f4");
extern const char sCpp[] __asm__("s_096e5260");
extern const char sSetCombiVersionData[] __asm__("s_096e5d90");
extern const char sDataNotOk[] __asm__("s_096e5da8");
extern const char sU996a[] __asm__("s_096e666c");
extern const char sReleaseVersion[] __asm__("s_096e5e10");
extern const char sGetRequestForAudiomanagerConfigTableVersion[] __asm__("s_096e5e38");
extern const char sCreateCSPAudioManagementProxy[] __asm__("s_096e53a8");
extern const char sAudioManagementDevCtrl[] __asm__("s_096e53c8");
extern const char sGetRequestForDvdDriveVersion[] __asm__("s_096e5e6c");
extern const char sCreateCSGDriveProxy[] __asm__("s_096e5308");
extern const char sInternalDrive[] __asm__("s_096e5320");
extern const char sDvdDriveVersion[] __asm__("s_096e5d3c");
extern const char sDvdDriveVersionIsNotAvailable[] __asm__("s_096e5d54");
extern const char sGetRequestForBthsInfo1[] __asm__("s_096e5e90");
extern const char sCreateCSPHBthsHmiCtrlProxy1[] __asm__("s_096e5330");
extern const char sBths1[] __asm__("s_096e5350");
extern const char sSerialNumber[] __asm__("s_096e5c9c");
extern const char sSystemName[] __asm__("s_096e5cac");
extern const char sHwVersionNumber[] __asm__("s_096e5cb8");
extern const char sHwNumber[] __asm__("s_096e5ccc");
extern const char sSwVersion[] __asm__("s_096e5cd8");
extern const char sSparePartNumber[] __asm__("s_096e5ce4");
extern const char sHandsetName[] __asm__("s_096e5cf8");
extern const char sBthsInfo1IsNotAvailable[] __asm__("s_096e5d08");
extern const char sGetRequestForBthsInfo2[] __asm__("s_096e5eac");
extern const char sCreateCSPHBthsHmiCtrlProxy2[] __asm__("s_096e5358");
extern const char sBths2[] __asm__("s_096e5378");
extern const char sRequestReadBufferInvalidKey[] __asm__("s_096e5ec8");

void CEngineeringAccessPresCtrlVersionInfos::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    trace.info(sRequestReadBufferKey, key);
    CHBList<char> buffer;
    m_60 = 0;
    switch (key) {
    case 1: {
        trace.info(sRequestCombiVersion);
        if (mSPHDataDisplayProxyPtr == 0) {
            trace.info(sCreateCSPHDataDisplayProxy);
            mSPHDataDisplayProxyPtr = CSPHDataDisplayProxy::createProxy(sDataDisplayPresCtrl);
            if (mSPHDataDisplayProxyPtr == 0)
                hbAssertFailed(415, sCpp);
            mSPHDataDisplayProxyPtr->requestNotification(0xc0000001, this);
        }
        int state;
        CCombiVersion version(mSPHDataDisplayProxyPtr->getCombiVersion(state));
        if (state == 2) {
            trace.info(sSetCombiVersionData);
            hbBufferAppend(&buffer, manufacturerName(version));
            hbBufferAppend(&buffer, productionWeek(version));
            hbBufferAppend(&buffer, productionYear(version));
            hbBufferAppend(&buffer, version.m_partNumber);
            hbBufferAppend(&buffer, countryName(version));
            hbBufferAppend(&buffer, variantName(version));
            hbBufferAppend(&buffer, languageName(version));
            hbBufferAppend(&buffer, softwareVersion(version));
            hbBufferAppend(&buffer, version.m_hardwareMajor);
            hbBufferAppend(&buffer, version.m_hardwareMinor);
            hbBufferAppend(&buffer, memorySize(version));
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, key, buffer, 0);
        } else {
            trace.info(sDataNotOk);
            mSPHDataDisplayProxyPtr->requestNotification(0xc0000001, this);
        }
        break;
    }
    case 0x1000: {
        CHBString release(sU996a);
        const int major = 22;
        const int minor = 1;
        const int year = 2013;
        if (trace.isEnabled(64))
            trace.debug(sReleaseVersion, release.c_str(), major, minor, year);
        hbBufferAppend(&buffer, release);
        hbBufferAppend(&buffer, major);
        hbBufferAppend(&buffer, minor);
        hbBufferAppend(&buffer, year);
        hbBufferTerminate(&buffer);
        m_listener->responseReadBuffer(1, key, buffer, 0);
        break;
    }
    case 0x1008:
        trace.info(sGetRequestForAudiomanagerConfigTableVersion);
        if (mSPAudioManagementProxyPtr == 0) {
            trace.info(sCreateCSPAudioManagementProxy);
            mSPAudioManagementProxyPtr = CSPAudioManagementProxy::createProxy(sAudioManagementDevCtrl);
            if (mSPAudioManagementProxyPtr == 0)
                hbAssertFailed(473, sCpp);
        }
        mSPAudioManagementProxyPtr->requestNotification(0x80000000, this);
        mSPAudioManagementProxyPtr->requestTableVersion(this);
        break;
    case 0x1009: {
        trace.info(sGetRequestForDvdDriveVersion);
        if (mSGDriveControlProxyPtr == 0) {
            trace.info(sCreateCSGDriveProxy);
            mSGDriveControlProxyPtr = CSGDriveControlProxy::createProxy(sInternalDrive);
            if (mSGDriveControlProxyPtr == 0)
                hbAssertFailed(487, sCpp);
            mSGDriveControlProxyPtr->requestNotification(0xc0000003, this);
        }
        CDriveInformation information(mSGDriveControlProxyPtr->getDriveInformation(m_60));
        if (m_60 == 2) {
            CHBString version(information.m_version);
            if (trace.isEnabled(64))
                trace.debug(sDvdDriveVersion, version.c_str());
            hbBufferAppend(&buffer, version);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, key, buffer, 0);
        } else {
            trace.info(sDvdDriveVersionIsNotAvailable);
            mSGDriveControlProxyPtr->requestNotification(0xc0000003, this);
        }
        break;
    }
    case 0x100a: {
        trace.info(sGetRequestForBthsInfo1);
        if (mSPHBthsHmiCtrlProxy1Ptr == 0) {
            trace.info(sCreateCSPHBthsHmiCtrlProxy1);
            mSPHBthsHmiCtrlProxy1Ptr = CSPHBthsHmiCtrlProxy::createProxy(sBths1);
            if (mSPHBthsHmiCtrlProxy1Ptr == 0)
                hbAssertFailed(515, sCpp);
            mSPHBthsHmiCtrlProxy1Ptr->requestNotification(0xc0000001, this);
        }
        const CBthsInfo &info = mSPHBthsHmiCtrlProxy1Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            hbBufferAppend(&buffer, sSerialNumber);
            hbBufferAppend(&buffer, info.m_serialNumber);
            hbBufferAppend(&buffer, sSystemName);
            hbBufferAppend(&buffer, info.m_systemName);
            hbBufferAppend(&buffer, sHwVersionNumber);
            hbBufferAppend(&buffer, info.m_hardwareVersion);
            hbBufferAppend(&buffer, sHwNumber);
            hbBufferAppend(&buffer, info.m_hardwareNumber);
            hbBufferAppend(&buffer, sSwVersion);
            hbBufferAppend(&buffer, info.m_softwareVersion);
            hbBufferAppend(&buffer, sSparePartNumber);
            hbBufferAppend(&buffer, info.m_sparePartNumber);
            hbBufferAppend(&buffer, sHandsetName);
            hbBufferAppend(&buffer, info.m_handsetName);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, key, buffer, 0);
        } else {
            trace.info(sBthsInfo1IsNotAvailable);
            mSPHBthsHmiCtrlProxy1Ptr->requestNotification(0xc0000001, this);
        }
        break;
    }
    case 0x100b: {
        trace.info(sGetRequestForBthsInfo2);
        if (mSPHBthsHmiCtrlProxy2Ptr == 0) {
            trace.info(sCreateCSPHBthsHmiCtrlProxy2);
            mSPHBthsHmiCtrlProxy2Ptr = CSPHBthsHmiCtrlProxy::createProxy(sBths2);
            if (mSPHBthsHmiCtrlProxy2Ptr == 0)
                hbAssertFailed(554, sCpp);
            mSPHBthsHmiCtrlProxy2Ptr->requestNotification(0xc0000001, this);
        }
        const CBthsInfo &info = mSPHBthsHmiCtrlProxy2Ptr->getBthsInfo(m_60);
        if (m_60 == 2) {
            hbBufferAppend(&buffer, sSerialNumber);
            hbBufferAppend(&buffer, info.m_serialNumber);
            hbBufferAppend(&buffer, sSystemName);
            hbBufferAppend(&buffer, info.m_systemName);
            hbBufferAppend(&buffer, sHwVersionNumber);
            hbBufferAppend(&buffer, info.m_hardwareVersion);
            hbBufferAppend(&buffer, sHwNumber);
            hbBufferAppend(&buffer, info.m_hardwareNumber);
            hbBufferAppend(&buffer, sSwVersion);
            hbBufferAppend(&buffer, info.m_softwareVersion);
            hbBufferAppend(&buffer, sSparePartNumber);
            hbBufferAppend(&buffer, info.m_sparePartNumber);
            hbBufferAppend(&buffer, sHandsetName);
            hbBufferAppend(&buffer, info.m_handsetName);
            hbBufferTerminate(&buffer);
            m_listener->responseReadBuffer(1, key, buffer, 0);
        } else {
            trace.info(sBthsInfo1IsNotAvailable);
            mSPHBthsHmiCtrlProxy2Ptr->requestNotification(0xc0000001, this);
        }
        break;
    }
    default:
        trace.info(sRequestReadBufferInvalidKey);
        m_listener->responseReadBuffer(1, key, buffer, ENG_INVALID_KEY);
        break;
    }
}
