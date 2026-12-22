#ifndef CENGINEERINGACCESSPRESCTRLAUDIOMANAGEMENT_H
#define CENGINEERINGACCESSPRESCTRLAUDIOMANAGEMENT_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CEngineeringAccessPresCtrlAudioManagement : public CEngineeringAccessPresCtrlBase,
    public CSPAudioManagementListener,
    public CSPHSoundListener,
    public CSPHAMEngineeringListener,
    public CSPHAudioManagementListener,
    public CSPHMediaRecorderDiagnosisListener {
public:
    CEngineeringAccessPresCtrlAudioManagement(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlAudioManagement();
    virtual void unregisterNotifications() __asm__("FUN_08938b34");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_0893a558");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_08938e28");
    virtual void registerNotifications() __asm__("FUN_08938850");
    virtual void processEvent(const CSPAudioManagementNotificationEvent &event) __asm__("FUN_08939818");
    virtual void processEvent(const CSPHSoundNotificationEvent &event) __asm__("FUN_08939b24");
    virtual void processEvent(const CSPHAMEngineeringNotificationEvent &event) __asm__("FUN_0893a16c");
    virtual void processEvent(const CSPHAudioManagementNotificationEvent &event) __asm__("FUN_0893a1a8");
    virtual void processEvent(const CSPHMediaRecorderDiagnosisNotificationEvent &event) __asm__("FUN_0893a344");

    void setSoundPosition(const int &position) __asm__("FUN_0893a354");

private:
    CSPAudioManagementProxy *mSPAudioManagementProxyPtr;
    CSPHSoundProxy *mSPHSoundProxyPtr;
    CSPHAMEngineeringProxy *mSPHAMEngineeringProxyPtr;
    CSPHAudioManagementProxy *mSPHAudioManagementProxyPtr;
    CSPHMediaRecorderDiagnosisProxy *mSPHMediaRecorderDiagnosisProxyPtr;
    short m_200;
    int m_204;
    int m_208;
    struct {
        short m_entertainmentLowering;
        short m_entertainmentMin;
        short m_entertainmentMax;
        short m_sdsMin;
        short m_sdsMax;
        short m_naviMin;
        short m_naviMax;
        short m_telephoneMin;
        short m_telephoneMax;
        short m_trafficMin;
        short m_trafficMax;
    } m_limits;
};

#endif
