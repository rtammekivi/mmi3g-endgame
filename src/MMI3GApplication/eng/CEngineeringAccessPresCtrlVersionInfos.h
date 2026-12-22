#ifndef CENGINEERINGACCESSPRESCTRLVERSIONINFOS_H
#define CENGINEERINGACCESSPRESCTRLVERSIONINFOS_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CEngineeringAccessPresCtrlVersionInfos : public CEngineeringAccessPresCtrlBase,
    public CSPHDataDisplayListener,
    public CSPSwdlDevCtrlListener,
    public CSPAudioManagementListener,
    public CSGDriveControlListener,
    public CSPHBthsHmiCtrlListener,
    public CDiagnoseSpeechListener,
    public CSGVersionInfoClientListener {
public:
    CEngineeringAccessPresCtrlVersionInfos(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlVersionInfos();
    void removeAllNotifications() __asm__("FUN_089511fc");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_0895223c");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_08950664");
    virtual void requestAddNotification(const EngKey &key) __asm__("FUN_0894facc");
    virtual void requestRemoveNotification(const EngKey &key) __asm__("FUN_0894fed0");
    virtual void v13() __asm__("FUN_08951364");
    virtual void processEvent(const CSPHDataDisplayNotificationEvent &event) __asm__("FUN_08951f98");
    virtual void processEvent(const CSPSwdlDevCtrlNotificationEvent &event) __asm__("FUN_08952a78");
    virtual void processEvent(const CSPAudioManagementNotificationEvent &event) __asm__("FUN_089517d8");
    virtual void processEvent(const CSGDriveControlNotificationEvent &event) __asm__("FUN_08951df4");
    virtual void processEvent(const CSPHBthsHmiCtrlNotificationEvent &event) __asm__("FUN_08951ad0");
    virtual void processEvent(const CDiagnoseSpeechNotificationEvent &event) __asm__("FUN_08951658");
    virtual void processEvent(const CSGVersionInfoClientNotificationEvent &event) __asm__("FUN_08952e14");

private:
    CHBString manufacturerName(const CCombiVersion &version) __asm__("FUN_08950194");
    CHBString countryName(const CCombiVersion &version) __asm__("FUN_08950244");
    CHBString variantName(const CCombiVersion &version) __asm__("FUN_08950304");
    CHBString languageName(const CCombiVersion &version) __asm__("FUN_08950398");
    CHBString memorySize(const CCombiVersion &version) __asm__("FUN_08950448");
    CHBString softwareVersion(const CCombiVersion &version) __asm__("FUN_089504e8");
    CHBString productionWeek(const CCombiVersion &version) __asm__("FUN_08950564");
    CHBString productionYear(const CCombiVersion &version) __asm__("FUN_089505d8");

    CSPHDataDisplayProxy *mSPHDataDisplayProxyPtr;
    CSPSwdlDevCtrlProxy *mSPSwdlDevCtrlProxyPtr;
    CSPAudioManagementProxy *mSPAudioManagementProxyPtr;
    CSGDriveControlProxy *mSGDriveControlProxyPtr;
    CSPHBthsHmiCtrlProxy *mSPHBthsHmiCtrlProxy1Ptr;
    CSPHBthsHmiCtrlProxy *mSPHBthsHmiCtrlProxy2Ptr;
    CDiagnoseSpeechProxy *mDiagnoseSpeechProxyPtr;
    CSGVersionInfoClientProxy *mSGVersionInfoClientProxyPtr;
};

#endif
