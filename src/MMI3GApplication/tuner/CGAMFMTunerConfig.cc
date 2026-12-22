/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZTV17CGAMFMTunerConfig=0x094908f0 _ZN17CGAMFMTunerConfigC2Ev=0x0834be08 _ZN17CGAMFMTunerConfigC1Ev=0x0834bf04 _ZN17CGAMFMTunerConfigC1ERKS_=0x0834c7b0 _ZN15CTunerBlockListC1Ev=0x0834bc6c _ZN16CTunerRegionListC1Ev=0x0834bdf0 _ZN15CTunerBlockListC1ERKS_=0x0834c610 _ZN16CTunerRegionListC1ERKS_=0x0834c79c */
#include "CGAMFMTunerConfig.h"

CGAMFMTunerConfig::CGAMFMTunerConfig()
    : m_dynamicConfiguration(0), m_sourceFM(-2), m_sourceSW(-2), m_sourceLW(-2), m_sourceAM(-2), m_sourceWB(-2),
      m_sourceTA(-2), m_sourcePTY31(-2), m_sink(-2), m_audioFocusEnabled(1), m_stationsTriggerMode(0),
      m_keepAfterDisconnect(0), m_stationCount(10), m_presetCount(10), m_stationArraySize(51), m_pty31Enabled(0),
      m_pty31SwitchEnabled(0), m_pty31EscapeEnabled(0), m_stereoStatusEnabled(0), m_tpStatusEnabled(0),
      m_dttpSelectionEnabled(0), m_lastSituationDivisor(1), m_regionDivisor(1), m_stationDivisor(1),
      m_presetsEnabled(0), m_stationsTriggerEnabled(0), m_scanEnabled(0), m_ptySeekEnabled(0), m_taInfoEnabled(1),
      m_piSearchDisabled(1), m_checkFrequency(0), m_radiotextEnabled(0), m_autostoreEnabled(1), m_hdTunerEnabled(0),
      m_tmcStatusEnabled(0), m_diagnosticsEnabled(1), m_restoreLastSettings(0), m_directControl(0),
      m_tunerOccupiedEnabled(0), m_instanceId(1), m_queryBlockName(0)
{
    m_abortWaveband[0] = 1;
    m_abortWaveband[1] = 1;
    m_abortWaveband[2] = 1;
    m_abortWaveband[3] = 1;
    m_abortWaveband[4] = 1;
    m_abortWaveband[5] = 1;
    m_abortWaveband[6] = 0;
    m_abortWaveband[7] = 0;
    m_abortWaveband[8] = 0;
    m_abortExclusive[0] = 0;
    m_abortExclusive[1] = 0;
    m_abortExclusive[2] = 0;
    m_abortExclusive[3] = 0;
    m_abortExclusive[4] = 0;
    m_abortExclusive[5] = 1;
    m_abortExclusive[6] = 0;
    m_abortExclusive[7] = 0;
    m_abortExclusive[8] = 0;
    m_abortAnnouncement[0] = 1;
    m_abortAnnouncement[1] = 1;
    m_abortAnnouncement[2] = 1;
    m_abortAnnouncement[3] = 1;
    m_abortAnnouncement[4] = 1;
    m_abortAnnouncement[5] = 1;
    m_abortAnnouncement[6] = 1;
    m_abortAnnouncement[7] = 1;
    m_abortAnnouncement[8] = 0;
}

CGAMFMTunerConfig::CGAMFMTunerConfig(const CGAMFMTunerConfig &other)
    : m_dynamicConfiguration(other.m_dynamicConfiguration), m_sourceFM(other.m_sourceFM),
      m_sourceSW(other.m_sourceSW), m_sourceLW(other.m_sourceLW), m_sourceAM(other.m_sourceAM),
      m_sourceWB(other.m_sourceWB), m_sourceTA(other.m_sourceTA), m_sourcePTY31(other.m_sourcePTY31),
      m_sink(other.m_sink), m_audioFocusEnabled(other.m_audioFocusEnabled),
      m_stationsTriggerMode(other.m_stationsTriggerMode), m_keepAfterDisconnect(other.m_keepAfterDisconnect),
      m_stationCount(other.m_stationCount), m_presetCount(other.m_presetCount),
      m_stationArraySize(other.m_stationArraySize), m_pty31Enabled(other.m_pty31Enabled),
      m_pty31SwitchEnabled(other.m_pty31SwitchEnabled), m_pty31EscapeEnabled(other.m_pty31EscapeEnabled),
      m_stereoStatusEnabled(other.m_stereoStatusEnabled), m_tpStatusEnabled(other.m_tpStatusEnabled),
      m_dttpSelectionEnabled(other.m_dttpSelectionEnabled), m_lastSituationDivisor(other.m_lastSituationDivisor),
      m_regionDivisor(other.m_regionDivisor), m_stationDivisor(other.m_stationDivisor),
      m_presetsEnabled(other.m_presetsEnabled), m_stationsTriggerEnabled(other.m_stationsTriggerEnabled),
      m_scanEnabled(other.m_scanEnabled), m_ptySeekEnabled(other.m_ptySeekEnabled),
      m_taInfoEnabled(other.m_taInfoEnabled), m_piSearchDisabled(other.m_piSearchDisabled),
      m_checkFrequency(other.m_checkFrequency), m_radiotextEnabled(other.m_radiotextEnabled),
      m_autostoreEnabled(other.m_autostoreEnabled), m_hdTunerEnabled(other.m_hdTunerEnabled),
      m_tmcStatusEnabled(other.m_tmcStatusEnabled), m_diagnosticsEnabled(other.m_diagnosticsEnabled),
      m_restoreLastSettings(other.m_restoreLastSettings), m_directControl(other.m_directControl),
      m_tunerOccupiedEnabled(other.m_tunerOccupiedEnabled), m_instanceId(other.m_instanceId),
      m_queryBlockName(other.m_queryBlockName), m_blocks(other.m_blocks), m_regions(other.m_regions)
{
    for (unsigned i = 0; i < REQUEST_COUNT; i++) {
        m_abortWaveband[i] = other.m_abortWaveband[i];
        m_abortExclusive[i] = other.m_abortExclusive[i];
        m_abortAnnouncement[i] = other.m_abortAnnouncement[i];
    }
}
