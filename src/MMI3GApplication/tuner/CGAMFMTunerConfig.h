#ifndef CGAMFMTUNERCONFIG_H
#define CGAMFMTUNERCONFIG_H

#pragma interface

#include "CHBString.h"

struct CTunerBlockList {
    CTunerBlockList() __asm__("FUN_0834bc6c");
    CTunerBlockList(const CTunerBlockList &other) __asm__("FUN_0834c610");

    int m_count;
    int m_4[7];
};

struct CTunerRegionList {
    CTunerRegionList() __asm__("FUN_0834bdf0");
    CTunerRegionList(const CTunerRegionList &other) __asm__("FUN_0834c79c");

    int m_0[26];
};

class CGAMFMTunerConfig {
public:
    enum { REQUEST_COUNT = 10 };

    CGAMFMTunerConfig();
    CGAMFMTunerConfig(const CGAMFMTunerConfig &other);
    virtual ~CGAMFMTunerConfig();

    int isDynamicConfiguration() const { return m_dynamicConfiguration; }
    int getSourceFM() const { return m_sourceFM; }
    int getSourceSW() const { return m_sourceSW; }
    int getSourceLW() const { return m_sourceLW; }
    int getSourceAM() const { return m_sourceAM; }
    int getSourceWB() const { return m_sourceWB; }
    int getSourcePTY31() const __asm__("FUN_0834ba1a");
    int getStationsTriggerMode() const { return m_stationsTriggerMode; }
    int getSourceTA() const { return m_sourceTA; }
    int isAudioFocusEnabled() const { return m_audioFocusEnabled; }
    int isKeptAfterDisconnect() const { return m_keepAfterDisconnect; }
    int getAbortWaveband(int request) const { return m_abortWaveband[request]; }
    int getAbortExclusive(int request) const { return m_abortExclusive[request]; }
    int getAbortAnnouncement(int request) const { return m_abortAnnouncement[request]; }
    int isPTY31Enabled() const { return m_pty31Enabled; }
    int isPTY31SwitchEnabled() const { return m_pty31SwitchEnabled; }
    int isStereoStatusEnabled() const { return m_stereoStatusEnabled; }
    int isTPStatusEnabled() const { return m_tpStatusEnabled; }
    int isDTTPSelectionEnabled() const { return m_dttpSelectionEnabled; }
    unsigned getLastSituationDivisor() const { return m_lastSituationDivisor; }
    unsigned getRegionDivisor() const { return m_regionDivisor; }
    int arePresetsEnabled() const { return m_presetsEnabled; }
    int isStationsTriggerEnabled() const { return m_stationsTriggerEnabled; }
    int isPTYSeekEnabled() const { return m_ptySeekEnabled; }
    int isPISearchDisabled() const { return m_piSearchDisabled; }
    int isRadiotextEnabled() const { return m_radiotextEnabled; }
    int isHDTunerEnabled() const { return m_hdTunerEnabled; }
    int isTMCStatusEnabled() const { return m_tmcStatusEnabled; }
    int isDirectControl() const { return m_directControl; }
    int isTunerOccupiedEnabled() const { return m_tunerOccupiedEnabled; }
    int isBlockNameQueried() const
    {
        if (m_queryBlockName)
            return 1;
        return 0;
    }
    const int *findHDTunerSupport(const CHBString &blockName) const __asm__("FUN_0834c240");
    int hasRegion(const int &region) const __asm__("FUN_0834c460");
    const struct STunerRegion &getRegion(const int &region) const __asm__("FUN_0834c428");

    int m_dynamicConfiguration;
    int m_sourceFM;
    int m_sourceSW;
    int m_sourceLW;
    int m_sourceAM;
    int m_sourceWB;
    int m_sourceTA;
    int m_sourcePTY31;
    int m_sink;
    int m_audioFocusEnabled;
    int m_stationsTriggerMode;
    int m_keepAfterDisconnect;
    unsigned char m_stationCount;
    unsigned char m_presetCount;
    unsigned char m_stationArraySize;
    int m_abortWaveband[REQUEST_COUNT];
    int m_abortExclusive[REQUEST_COUNT];
    int m_abortAnnouncement[REQUEST_COUNT];
    int m_pty31Enabled;
    int m_pty31SwitchEnabled;
    int m_pty31EscapeEnabled;
    int m_stereoStatusEnabled;
    int m_tpStatusEnabled;
    int m_dttpSelectionEnabled;
    int m_lastSituationDivisor;
    int m_regionDivisor;
    int m_stationDivisor;
    int m_presetsEnabled;
    int m_stationsTriggerEnabled;
    int m_scanEnabled;
    int m_ptySeekEnabled;
    int m_taInfoEnabled;
    int m_piSearchDisabled;
    int m_checkFrequency;
    int m_radiotextEnabled;
    int m_autostoreEnabled;
    int m_hdTunerEnabled;
    int m_tmcStatusEnabled;
    int m_diagnosticsEnabled;
    int m_restoreLastSettings;
    int m_directControl;
    int m_tunerOccupiedEnabled;
    unsigned char m_instanceId;
    int m_queryBlockName;
    CTunerBlockList m_blocks;
    CTunerRegionList m_regions;
};

#endif
