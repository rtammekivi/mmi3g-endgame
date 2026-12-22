#ifndef CENGINEERINGACCESSPRESCTRLSDS_H
#define CENGINEERINGACCESSPRESCTRLSDS_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

template <> CHBList<CHBString>::CHBList();
template <> CHBList<CHBString>::CHBList(const CHBList<CHBString> &other);
template <> CHBList<CHBString>::~CHBList();
template <> const CHBString &CHBList<CHBString>::operator[](int index) const __asm__("FUN_0806c590");
template <> CHBString &CHBList<CHBString>::operator[](int index) __asm__("FUN_080643b4");
template <> void CHBList<CHBString>::append(const CHBString &value) __asm__("FUN_08064d54");

class CEngineeringAccessPresCtrlSds : public CEngineeringAccessPresCtrlBase,
    public CSPHPersistenceListener,
    public CDiagnoseSpeechListener {
public:
    CEngineeringAccessPresCtrlSds(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlSds();
    virtual void unregisterNotifications() __asm__("FUN_0893576c");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_089357a4");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_089366b8");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_08936b60");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_08937dd8");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_08935f68");
    virtual void registerNotifications() __asm__("FUN_0893568c");
    virtual void processEvent(const CSPHPersistenceNotificationEvent &event) __asm__("FUN_089379ec");
    virtual void processEvent(const CDiagnoseSpeechNotificationEvent &event) __asm__("FUN_08935d2c");

private:
    CSPHPersistenceProxy *mSPHPersistenceProxyPtr;
    CDiagnoseSpeechProxy *mDiagnoseSpeechProxyPtr;
    int mActiveAudioArrayForRecord[12];
    CHBList<CHBString> m_recordNames;
};

#endif
