#ifndef CENGINEERINGACCESSPRESCTRLAMFMRADIO_H
#define CENGINEERINGACCESSPRESCTRLAMFMRADIO_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CAmFmStationIds {
public:
    CAmFmStationIds();

    int m_ids[4];
};

class CEngineeringAccessPresCtrlAmFmRadio : public CEngineeringAccessPresCtrlBase,
    public CSPHAMFMTunerListener,
    public CSPHAMFMTunerEngineeringListener {
public:
    CEngineeringAccessPresCtrlAmFmRadio(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlAmFmRadio();
    virtual void unregisterNotifications() __asm__("FUN_0894cd2c");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_0894e2c0");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_0894d8ac");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_0894e86c");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_0894cf2c");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_0894d178");
    virtual void registerNotifications() __asm__("FUN_0894cac4");
    virtual void processEvent(const CSPHAMFMTunerNotificationEvent &event) __asm__("FUN_0894d7a8");
    virtual void processEvent(const CSPHAMFMTunerEngineeringNotificationEvent &event) __asm__("FUN_0894d820");

    int minimumFrequency(int band) __asm__("FUN_0894d84c");
    int currentBand() __asm__("FUN_0894cee0");
    int hasBand(int band) __asm__("FUN_0894e188");
    int frequencyFactor(unsigned frequency, int band) __asm__("FUN_0894e1f8");

private:
    CSPHAMFMTunerProxy *mSPHAMFMTunerProxyPtr;
    CSPHAMFMTunerEngineeringProxy *mSPHAMFMTunerEngineeringProxyPtr;
    EngKey m_pendingKey;
    int m_pendingValue;
    int m_frequency;
    unsigned char m_stationSlot;
    CAmFmStationIds m_station;
};

#endif
