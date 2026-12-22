#ifndef CTMCTUNERDEVCONTROLLER_H
#define CTMCTUNERDEVCONTROLLER_H

#pragma interface

#include "CSDTPDevController.h"

class CSNCTMCTunerListener {
public:
    CSNCTMCTunerListener();
    virtual ~CSNCTMCTunerListener();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CTMCRingListener {
public:
    CTMCRingListener();
    virtual ~CTMCRingListener();
    virtual void onRingData(const CSDTPRingEvent &event);
    void attach() __asm__("FUN_081b3e74");
    void detach() __asm__("FUN_081b3e90");

private:
    int m_4[3];
};

struct CTmcFilterData {
    CTmcFilterData();
    ~CTmcFilterData();

    unsigned char m_service;
    unsigned char m_messageGeographicalScope;
    unsigned char m_country;
    unsigned char m_locationTable;
    unsigned char m_serviceTable;
    char m_name[8];
};

class CTmcSelectionFilter {
public:
    CTmcSelectionFilter();
    virtual ~CTmcSelectionFilter();

    unsigned short m_mode;
    unsigned short m_identification;
    CTmcFilterData m_data;
    int m_24;
};

struct CTmcStation {
    int m_0;
    int m_selection;
    unsigned short m_identification;
    CHBString m_name;
    int m_16;
    CMostPayload m_data;
    int m_quality;
};

class CTmcFilterList {
public:
    int size() const { return m_count; }
    const CTmcSelectionFilter &at(int index) const __asm__("FUN_081b47dc");

private:
    int m_count;
    int m_4[9];
};

class CTmcStationList {
public:
    int size() const { return m_count; }
    const CTmcStation &at(int index) const __asm__("FUN_081b4a40");

private:
    int m_count;
    int m_4[14];
};

class CSNCTMCTunerProxy {
public:
    void requestNotification(unsigned id, CSNCTMCTunerListener *listener) __asm__("FUN_08e4a5dc");
    void removeNotification(unsigned id, CSNCTMCTunerListener *listener) __asm__("FUN_08e4a5f0");
    void release() __asm__("FUN_08e4a594");
    void setSwitch(int on) __asm__("FUN_08e4a66c");
    void setSelectionFilter(unsigned char index, const CTmcSelectionFilter &filter) __asm__("FUN_08e4a6c8");

    int m_0[25];
    int m_switch;
    CTmcFilterList m_filters;
    CTmcStationList m_stations;
    CMostPayload m_data;
    int m_status;
    unsigned short m_settings;
    int m_switchState;
    int m_filtersState;
    int m_stationsState;
    int m_dataState;
    int m_statusState;
    int m_settingsState;
};

CSNCTMCTunerProxy *getTMCTunerProxy(const char *name) __asm__("FUN_08e4a524");

struct CTmcFilterRequest {
    unsigned char m_index;
    unsigned short m_mode;
    unsigned short m_identification;
    unsigned char m_service;
    unsigned char m_messageGeographicalScope;
    unsigned char m_country;
    unsigned char m_locationTable;
    unsigned char m_serviceTable;
};

class CTMCTunerDevController : public CHBObject,
                               public CMoipDaemonStub,
                               public CSNCTMCTunerListener,
                               public CTMCRingListener,
                               public CHBTimerListener {
public:
    CTMCTunerDevController();
    virtual ~CTMCTunerDevController();
    virtual void onUpdate(const SNCUpdateEvent &event) __asm__("FUN_081b496c");
    virtual void onRingData(const CSDTPRingEvent &event) __asm__("FUN_081b3ebc");
    virtual void onTimer(const CHBTimerEvent &event) __asm__("FUN_081b4fc0");
    virtual void checkRing() __asm__("FUN_081b4dc4");

private:
    void requestSelectionFilter(const CTmcFilterRequest *request) __asm__("FUN_081b3ed0");
    void requestCompleteStatus() __asm__("FUN_081b3f84");
    void storeData(const void *data, int size) __asm__("FUN_081b3fac");
    void sendData() __asm__("FUN_081b4064");
    void sendSettings() __asm__("FUN_081b41c4");
    void sendSwitch() __asm__("FUN_081b4240");
    void sendStatus() __asm__("FUN_081b42b8");
    void sendSelectionFilters() __asm__("FUN_081b4814");
    void sendStations() __asm__("FUN_081b4a78");
    void requestStations() __asm__("FUN_081b4c30");
    void continueRing() __asm__("FUN_081b4d7c");

    CSNCTMCTunerProxy *m_proxy;
    CHBTimer m_timer;
    int m_state;
    CSDTPLogger m_logger;
};

extern CACRing tmcTunerRing __asm__("d_09a75de8");

#endif
