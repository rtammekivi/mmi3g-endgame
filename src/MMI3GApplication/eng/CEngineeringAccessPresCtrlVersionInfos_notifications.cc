/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlVersionInfos.h"

extern const CHBTraceInfo traceRequestAddNotification __asm__("d_09d04d74");
extern const CHBTraceInfo traceRequestRemoveNotification __asm__("d_09d04d68");
extern const char sRequestAddNotificationKey[] __asm__("s_096e528c");
extern const char sCreateCSPHDataDisplayProxy[] __asm__("s_096e52d8");
extern const char sDataDisplayPresCtrl[] __asm__("s_096e52f4");
extern const char sCpp[] __asm__("s_096e5260");
extern const char sCreateCSGDriveProxy[] __asm__("s_096e5308");
extern const char sInternalDrive[] __asm__("s_096e5320");
extern const char sCreateCSPHBthsHmiCtrlProxy1[] __asm__("s_096e5330");
extern const char sBths1[] __asm__("s_096e5350");
extern const char sCreateCSPHBthsHmiCtrlProxy2[] __asm__("s_096e5358");
extern const char sBths2[] __asm__("s_096e5378");
extern const char sCreateCDiagnoseSpeechProxy[] __asm__("s_096e5380");
extern const char sSSSDiagnose[] __asm__("s_096e539c");
extern const char sCreateCSPAudioManagementProxy[] __asm__("s_096e53a8");
extern const char sAudioManagementDevCtrl[] __asm__("s_096e53c8");
extern const char sCreateCSGVersionInfoClientProxy[] __asm__("s_096e53e0");
extern const char sNADPhone[] __asm__("s_096e5404");
extern const char sCreateCSPSwdlDevCtrlProxy[] __asm__("s_096e5410");
extern const char sSoftwareDownloadPresCtrl[] __asm__("s_096e542c");
extern const char sNothingToDo[] __asm__("s_096e5448");
extern const char sRequestAddNotificationInvalidKey[] __asm__("s_096e5458");
extern const char sRequestRemoveNotificationKey[] __asm__("s_096e54ac");
extern const char sCSPHDataDisplayProxy[] __asm__("s_096e54f8");
extern const char sCSGDriveProxy[] __asm__("s_096e5510");
extern const char sCSPHBthsHmiCtrlProxy1[] __asm__("s_096e5520");
extern const char sCSPHBthsHmiCtrlProxy2[] __asm__("s_096e5538");
extern const char sCDiagnoseSpeechProxy[] __asm__("s_096e5550");
extern const char sCSPAudioManagementProxy[] __asm__("s_096e5568");
extern const char sCSGVersionInfoClientProxy[] __asm__("s_096e5580");
extern const char sCSPSwdlDevCtrlProxy[] __asm__("s_096e559c");
extern const char sRequestRemoveNotificationInvalidKey[] __asm__("s_096e55b0");

void CEngineeringAccessPresCtrlVersionInfos::requestAddNotification(const EngKey &key)
{
    CHBTrace trace(&traceRequestAddNotification);
    trace.info(sRequestAddNotificationKey, key);
    switch (key) {
    case 0x1:
        if (mSPHDataDisplayProxyPtr == 0) {
            trace.info(sCreateCSPHDataDisplayProxy);
            mSPHDataDisplayProxyPtr = CSPHDataDisplayProxy::createProxy(sDataDisplayPresCtrl);
            if (mSPHDataDisplayProxyPtr == 0)
                hbAssertFailed(114, sCpp);
        }
        mSPHDataDisplayProxyPtr->requestNotification(0xc0000001, this);
        break;
    case 0x1009:
        if (mSGDriveControlProxyPtr == 0) {
            trace.info(sCreateCSGDriveProxy);
            mSGDriveControlProxyPtr = CSGDriveControlProxy::createProxy(sInternalDrive);
            if (mSGDriveControlProxyPtr == 0)
                hbAssertFailed(125, sCpp);
        }
        mSGDriveControlProxyPtr->requestNotification(0xc0000003, this);
        break;
    case 0x100a:
        if (mSPHBthsHmiCtrlProxy1Ptr == 0) {
            trace.info(sCreateCSPHBthsHmiCtrlProxy1);
            mSPHBthsHmiCtrlProxy1Ptr = CSPHBthsHmiCtrlProxy::createProxy(sBths1);
            if (mSPHBthsHmiCtrlProxy1Ptr == 0)
                hbAssertFailed(136, sCpp);
        }
        mSPHBthsHmiCtrlProxy1Ptr->requestNotification(0xc0000001, this);
        break;
    case 0x100b:
        if (mSPHBthsHmiCtrlProxy2Ptr == 0) {
            trace.info(sCreateCSPHBthsHmiCtrlProxy2);
            mSPHBthsHmiCtrlProxy2Ptr = CSPHBthsHmiCtrlProxy::createProxy(sBths2);
            if (mSPHBthsHmiCtrlProxy2Ptr == 0)
                hbAssertFailed(147, sCpp);
        }
        mSPHBthsHmiCtrlProxy2Ptr->requestNotification(0xc0000001, this);
        break;
    case 0x100c:
        if (mDiagnoseSpeechProxyPtr == 0) {
            trace.info(sCreateCDiagnoseSpeechProxy);
            mDiagnoseSpeechProxyPtr = CDiagnoseSpeechProxy::createProxy(sSSSDiagnose);
            if (mDiagnoseSpeechProxyPtr == 0)
                hbAssertFailed(158, sCpp);
        }
        mDiagnoseSpeechProxyPtr->requestNotification(0xc0000004, this);
        break;
    case 0x1008:
        if (mSPAudioManagementProxyPtr == 0) {
            trace.info(sCreateCSPAudioManagementProxy);
            mSPAudioManagementProxyPtr = CSPAudioManagementProxy::createProxy(sAudioManagementDevCtrl);
            if (mSPAudioManagementProxyPtr == 0)
                hbAssertFailed(173, sCpp);
        }
        mSPAudioManagementProxyPtr->requestNotification(0x80000000, this);
        break;
    case 0x100f:
        if (mSGVersionInfoClientProxyPtr == 0) {
            trace.info(sCreateCSGVersionInfoClientProxy);
            mSGVersionInfoClientProxyPtr = CSGVersionInfoClientProxy::createProxy(sNADPhone);
            if (mSGVersionInfoClientProxyPtr == 0)
                hbAssertFailed(184, sCpp);
        }
        mSGVersionInfoClientProxyPtr->requestNotification(0x80000000, this);
        break;
    case 0x1006:
        if (mSPSwdlDevCtrlProxyPtr == 0) {
            trace.info(sCreateCSPSwdlDevCtrlProxy);
            mSPSwdlDevCtrlProxyPtr = CSPSwdlDevCtrlProxy::createProxy(sSoftwareDownloadPresCtrl);
            if (mSPSwdlDevCtrlProxyPtr == 0)
                hbAssertFailed(195, sCpp);
        }
        mSPSwdlDevCtrlProxyPtr->requestNotification(0x80000007, this);
        break;
    case 0x2:
    case 0x1000:
    case 0x1005:
    case 0x1007:
    case 0x100d:
        trace.info(sNothingToDo);
        break;
    default:
        trace.warning(sRequestAddNotificationInvalidKey);
        break;
    }
}

void CEngineeringAccessPresCtrlVersionInfos::requestRemoveNotification(const EngKey &key)
{
    CHBTrace trace(&traceRequestRemoveNotification);
    trace.info(sRequestRemoveNotificationKey, key);
    switch (key) {
    case 0x1:
        if (mSPHDataDisplayProxyPtr) {
            trace.info(sCSPHDataDisplayProxy);
            mSPHDataDisplayProxyPtr->removeNotification(0xc0000001, this);
        }
        break;
    case 0x1009:
        if (mSGDriveControlProxyPtr) {
            trace.info(sCSGDriveProxy);
            mSGDriveControlProxyPtr->removeNotification(0xc0000003, this);
        }
        break;
    case 0x100a:
        if (mSPHBthsHmiCtrlProxy1Ptr) {
            trace.info(sCSPHBthsHmiCtrlProxy1);
            mSPHBthsHmiCtrlProxy1Ptr->removeNotification(0xc0000001, this);
        }
        break;
    case 0x100b:
        if (mSPHBthsHmiCtrlProxy2Ptr) {
            trace.info(sCSPHBthsHmiCtrlProxy2);
            mSPHBthsHmiCtrlProxy2Ptr->removeNotification(0xc0000001, this);
        }
        break;
    case 0x100c:
        if (mDiagnoseSpeechProxyPtr) {
            trace.info(sCDiagnoseSpeechProxy);
            mDiagnoseSpeechProxyPtr->removeNotification(0xc0000004, this);
        }
        break;
    case 0x1008:
        if (mSPAudioManagementProxyPtr) {
            trace.info(sCSPAudioManagementProxy);
            mSPAudioManagementProxyPtr->removeNotification(0x80000000, this);
        }
        break;
    case 0x100f:
        if (mSGVersionInfoClientProxyPtr) {
            trace.info(sCSGVersionInfoClientProxy);
            mSGVersionInfoClientProxyPtr->removeNotification(0x80000000, this);
        }
        break;
    case 0x1006:
        if (mSPSwdlDevCtrlProxyPtr) {
            trace.info(sCSPSwdlDevCtrlProxy);
            mSPSwdlDevCtrlProxyPtr->removeNotification(0x80000007, this);
        }
        break;
    case 0x2:
    case 0x1000:
    case 0x1005:
    case 0x1007:
    case 0x100d:
        trace.info(sNothingToDo);
        break;
    default:
        trace.warning(sRequestRemoveNotificationInvalidKey);
        break;
    }
}

void CEngineeringAccessPresCtrlVersionInfos::removeAllNotifications()
{
    if (mSPHDataDisplayProxyPtr) {
        mSPHDataDisplayProxyPtr->removeNotification(this);
        CSPHDataDisplayProxy::releaseProxy(sDataDisplayPresCtrl);
        mSPHDataDisplayProxyPtr = 0;
    }
    if (mSPSwdlDevCtrlProxyPtr) {
        mSPSwdlDevCtrlProxyPtr->removeNotification(this);
        CSPSwdlDevCtrlProxy::releaseProxy(sSoftwareDownloadPresCtrl);
        mSPSwdlDevCtrlProxyPtr = 0;
    }
    if (mSPAudioManagementProxyPtr) {
        mSPAudioManagementProxyPtr->removeNotification(this);
        CSPAudioManagementProxy::releaseProxy(sAudioManagementDevCtrl);
        mSPAudioManagementProxyPtr = 0;
    }
    if (mSGDriveControlProxyPtr) {
        mSGDriveControlProxyPtr->removeNotification(this);
        CSGDriveControlProxy::releaseProxy(sInternalDrive);
        mSGDriveControlProxyPtr = 0;
    }
    if (mSPHBthsHmiCtrlProxy1Ptr) {
        mSPHBthsHmiCtrlProxy1Ptr->removeNotification(this);
        CSPHBthsHmiCtrlProxy::releaseProxy(sBths1);
        mSPHBthsHmiCtrlProxy1Ptr = 0;
    }
    if (mSPHBthsHmiCtrlProxy2Ptr) {
        mSPHBthsHmiCtrlProxy2Ptr->removeNotification(this);
        CSPHBthsHmiCtrlProxy::releaseProxy(sBths2);
        mSPHBthsHmiCtrlProxy2Ptr = 0;
    }
    if (mDiagnoseSpeechProxyPtr) {
        mDiagnoseSpeechProxyPtr->removeNotification(this);
        CDiagnoseSpeechProxy::releaseProxy(sSSSDiagnose);
        mDiagnoseSpeechProxyPtr = 0;
    }
    if (mSGVersionInfoClientProxyPtr) {
        mSGVersionInfoClientProxyPtr->removeNotification(this);
        CSGVersionInfoClientProxy::releaseProxy(sNADPhone);
        mSGVersionInfoClientProxyPtr = 0;
    }
}
