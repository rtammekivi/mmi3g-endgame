#ifndef CGMMEZONEDEVCTRL_H
#define CGMMEZONEDEVCTRL_H

#pragma interface

#include "CGMmeDevCtrl.h"

class CGMmeZoneDevCtrl;

struct CGMmeZoneConfig {
    virtual ~CGMmeZoneConfig();

    int mmePriority() const { return m_mmePriority; }

    CHBString m_device;
    int m_8[3];
    int m_scanTime;
    int m_24[4];
    int m_maxNumOfConsecutiveNonplayableFiles;
    int m_enhancedSkipEnabled;
    int m_useTrackSessionArray;
    int m_mmePriority;
};

class CGMmeZoneEventReceiver {
public:
    CGMmeZoneEventReceiver();
    virtual ~CGMmeZoneEventReceiver();
    virtual void onNotifyEvent();

private:
    int m_4[3];
};

class CPropertyListener {
public:
    CPropertyListener();
    virtual ~CPropertyListener();
    virtual void onPropertyChanged();

private:
    int m_4[3];
};

class CGMmeZoneDmsAccess {
public:
    CGMmeZoneDmsAccess(CGMmeZoneDevCtrl *devCtrl, CMmeApi *api);
    ~CGMmeZoneDmsAccess();

private:
    int m_0[5];
};

class CGMmeZonePlayback {
public:
    CGMmeZonePlayback(CGMmeZoneDevCtrl *devCtrl, CMmeApi *api, const CHBString &zone);
    ~CGMmeZonePlayback();

private:
    int m_0[277];
};

class CGMmeZoneExplore {
public:
    CGMmeZoneExplore(CGMmeZoneDevCtrl *devCtrl, CMmeApi *api, const CHBString &zone);
    ~CGMmeZoneExplore();

private:
    int m_0[42];
};

class CGMmeZoneDvd {
public:
    CGMmeZoneDvd(CGMmeZoneDevCtrl *devCtrl, CMmeApi *api, const CHBString &zone);
    ~CGMmeZoneDvd();

private:
    int m_0[91];
};

class CGMmeZoneBrowse {
public:
    CGMmeZoneBrowse(CGMmeZoneDevCtrl *devCtrl, CMmeApi *api, const CHBString &zone);
    ~CGMmeZoneBrowse();

private:
    int m_0[63];
};

class CGMmeZoneDevCtrl : public CHBDeviceController,
                         public CGMmeZoneEventReceiver,
                         public CHBTimerReceiver,
                         public CPropertyListener {
public:
    CGMmeZoneDevCtrl(CGMmeZoneConfig *config);
    virtual ~CGMmeZoneDevCtrl();
    virtual void onNotifyEvent() __asm__("FUN_083efb7c");
    virtual void onTimer() __asm__("FUN_083f04a0");
    virtual void onPropertyChanged() __asm__("FUN_083f0380");

private:
    void *m_globalCtrl;
    CGMmeZoneConfig *m_config;
    CHBString m_name;
    CMmeApi m_api;
    CGMmeZoneDmsAccess m_dmsAccess;
    CGMmeZonePlayback m_playback;
    CGMmeZoneExplore m_explore;
    CGMmeZoneDvd m_dvd;
    CGMmeZoneBrowse m_browse;
    unsigned short m_eventWorker;
    int m_state;
    CMmeReconnectTimer m_timer;
    int m_isConnected;
    int m_isOperational;
};

#endif
