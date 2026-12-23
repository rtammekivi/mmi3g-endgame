#ifndef CENGINEERINGACCESSPRESCTRLDAB_H
#define CENGINEERINGACCESSPRESCTRLDAB_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"

struct CDabEnsemble {
    unsigned short m_id;
    unsigned char m_ecc;
    unsigned short m_frequency;
    int m_8;
    CHBString m_label;
};

struct CDabService {
    unsigned short m_id;
    unsigned short m_2;
    unsigned short m_ensemble;
    int m_8;
    CHBString m_label;
    int m_serviceId;
    CHBList<char> m_programmeTypes;
    int language(int index) const __asm__("FUN_09076a58");
};

struct CDabComponent {
    unsigned short m_id;
    unsigned short m_2;
    unsigned short m_ensemble;
    int m_8;
    CHBString m_label;
    int m_serviceId;
    unsigned short m_componentId;
    int m_primary;
};

struct CDabDataService {
    unsigned short m_id;
    int m_4;
    int m_8;
    CHBString m_label;
    int m_serviceId;
    unsigned short m_componentId;
    int m_type;
    int m_28;
    int m_32;
    int m_36;
    CHBString m_text;
    signed char m_state;
};

struct CDabReception {
    unsigned m_frequency;
    unsigned char m_version;
    unsigned char m_revision;
    signed char m_quality;
    signed char m_sync;
    signed char m_mute;
    unsigned char m_level;
};

struct CDabFrequency {
    unsigned m_frequency;
    CHBString m_label;
    unsigned short m_ensemble;
    unsigned char m_ecc;
};

struct CDabAnnouncement {
    int m_serviceId;
    unsigned short m_flags;
};

struct CDabLink {
    unsigned short m_id;
    unsigned char m_flags;
    unsigned char m_count;
    int m_serviceId;
    unsigned m_frequency;
};

struct CDabDataStatistics {
    unsigned m_values[12];
};

template <> const CDabEnsemble &CHBList<CDabEnsemble>::operator[](int index) const __asm__("FUN_088b25c8");
template <> const CDabService &CHBList<CDabService>::operator[](int index) const __asm__("FUN_088b2524");
template <> const CDabComponent &CHBList<CDabComponent>::operator[](int index) const __asm__("FUN_088b2368");
template <> const CDabDataService &CHBList<CDabDataService>::operator[](int index) const __asm__("FUN_088b2198");
template <> const CDabFrequency &CHBList<CDabFrequency>::operator[](int index) const __asm__("FUN_088b20f8");
template <> const CDabAnnouncement &CHBList<CDabAnnouncement>::operator[](int index) const __asm__("FUN_0892c7d8");
template <> const CDabLink &CHBList<CDabLink>::operator[](int index) const __asm__("FUN_0892c810");
template <> const CDabDataStatistics &CHBList<CDabDataStatistics>::operator[](int index) const __asm__("FUN_0892c848");
template <> const unsigned short &CHBList<unsigned short>::operator[](int index) const __asm__("FUN_080860a8");

class CSPHDABTunerProxy {
public:
    const CDabEnsemble &getEnsemble(int &state) const { state = m_ensembleState; return m_ensemble; }
    const CDabService &getService(int &state) const { state = m_serviceState; return m_service; }
    const CDabComponent &getComponent(int &state) const { state = m_componentState; return m_component; }
    const unsigned &getFrequency(int &state) const { state = m_frequencyState; return m_frequency; }
    const CHBList<CDabEnsemble> &getEnsembles(int &state) const { state = m_ensemblesState; return m_ensembles; }
    const CHBList<CDabService> &getServices(int &state) const { state = m_servicesState; return m_services; }
    const CHBList<CDabComponent> &getComponents(int &state) const { state = m_componentsState; return m_components; }
    const CHBList<CDabDataService> &getDataServices(int &state) const { state = m_dataServicesState; return m_dataServices; }

private:
    char m_0[0x64];
    CDabEnsemble m_ensemble;
    CDabService m_service;
    CDabComponent m_component;
    unsigned m_frequency;
    int m_b8;
    CHBList<CDabEnsemble> m_ensembles;
    CHBList<CDabService> m_services;
    CHBList<CDabComponent> m_components;
    CHBList<CDabDataService> m_dataServices;
    char m_16c[0x1e4 - 0x16c];
    int m_ensembleState;
    int m_serviceState;
    int m_componentState;
    int m_frequencyState;
    int m_ensemblesState;
    int m_servicesState;
    int m_componentsState;
    int m_dataServicesState;
};

class CSPHDABTunerEngineeringProxy {
public:
    const CDabReception &getReception(int &state) const { state = m_receptionState; return m_reception; }
    const int &getAntenna(int &state) const { state = m_antennaState; return m_antenna; }
    const CDabReception &getBackgroundReception(int &state) const { state = m_backgroundState; return m_background; }
    const CHBList<CDabFrequency> &getFrequencies(int &state) const { state = m_frequenciesState; return m_frequencies; }
    const CHBList<CDabAnnouncement> &getAnnouncements(int &state) const { state = m_announcementsState; return m_announcements; }
    const CHBList<CDabLink> &getLinks(int &state) const { state = m_linksState; return m_links; }
    const CHBList<CDabDataStatistics> &getDataStatistics(int &state) const { state = m_dataStatisticsState; return m_dataStatistics; }
    const CHBList<unsigned short> &getTable(int &state) const { state = m_tableState; return m_table; }

private:
    char m_0[0x64];
    int m_antenna;
    CDabReception m_reception;
    CDabReception m_background;
    char m_80[0x9c - 0x80];
    CHBList<CDabFrequency> m_frequencies;
    char m_b4[0xd4 - 0xb4];
    CHBList<CDabAnnouncement> m_announcements;
    CHBList<CDabLink> m_links;
    CHBList<CDabDataStatistics> m_dataStatistics;
    char m_13c[0x150 - 0x13c];
    CHBList<unsigned short> m_table;
    char m_160[0x18c - 0x160];
    int m_receptionState;
    int m_antennaState;
    int m_backgroundState;
    char m_198[0x1a8 - 0x198];
    int m_frequenciesState;
    char m_1ac[0x1b4 - 0x1ac];
    int m_announcementsState;
    int m_linksState;
    int m_dataStatisticsState;
    int m_1c0;
    int m_tableState;
};

class CSPHDABTunerNotificationEvent;
class CSPHDABTunerEngineeringNotificationEvent;

class CSPHDABTunerListener {
public:
    CSPHDABTunerListener();
    virtual ~CSPHDABTunerListener();
    virtual void processEvent(const CSPHDABTunerNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHDABTunerEngineeringListener {
public:
    CSPHDABTunerEngineeringListener();
    virtual ~CSPHDABTunerEngineeringListener();
    virtual void processEvent(const CSPHDABTunerEngineeringNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CEngineeringAccessPresCtrlDab : public CEngineeringAccessPresCtrlBase,
    public CSPHDABTunerListener,
    public CSPHDABTunerEngineeringListener {
public:
    CEngineeringAccessPresCtrlDab(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlDab();
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_0892d34c");
    virtual void processEvent(const CSPHDABTunerNotificationEvent &event);
    virtual void processEvent(const CSPHDABTunerEngineeringNotificationEvent &event);

private:
    CSPHDABTunerProxy *m_tuner;
    CSPHDABTunerEngineeringProxy *m_engineering;
};

#endif
