/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13STunerStationC1Ev=0x08445f9c _ZN13STunerStationD1Ev=0x08445fcc __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c _ZN20CTunerFunctionIdListD1Ev=0x080624a4 _ZN17CGAMFMTunerConfigC1Ev=0x0834be08 _ZN17CGAMFMTunerConfigD1Ev=0x0834bd34 _ZN17CTunerFocusStatesC1Ev=0x08347dec _ZN17CTunerFocusStatesD1Ev=0x08348198 _ZN13STunerSessionC1Ev=0x0808b18c _ZN13STunerSessionD1Ev=0x0808b128 */
#include "CGAMFMTunerDevCtrl.h"

void hbErrorMsg(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char msgDistance[] __asm__("s_0948f224");
extern const char msgBargraph[] __asm__("s_0948f234");
extern const CHBTraceInfo traceRegister __asm__("d_09cd8e40");
extern const char msgDynamic[] __asm__("s_0948f2cc");
extern const CHBTraceInfo traceCapabilities __asm__("d_09cd8e34");
extern const char msgHDTunerDisabled[] __asm__("s_0948f300");
extern const char fileNameDevCtrl[] __asm__("s_0948f2b4");
extern const char msgUnknownWaveband[] __asm__("s_0948f350");
extern const char msgUnknownSessionMethod[] __asm__("s_0948fb2c");
extern const char msgUnknownRegionMode[] __asm__("s_0948f370");
extern const char msgInvalidWaveband[] __asm__("s_0948f390");
extern const CHBTraceInfo traceProfile __asm__("d_09cd8d80");
extern const CHBTraceInfo traceBlockName __asm__("d_09cd8d8c");
extern const CHBTraceInfo traceATPresets __asm__("d_09cd8d98");
extern const CHBTraceInfo traceATStations __asm__("d_09cd8da4");
extern const CHBTraceInfo traceATStationsTrigger __asm__("d_09cd8db0");
extern const CHBTraceInfo traceDTStations __asm__("d_09cd8dbc");
extern const CHBTraceInfo traceDTStationsTrigger __asm__("d_09cd8dc8");
extern const CHBTraceInfo traceRadiotext __asm__("d_09cd8dd4");
extern const CHBTraceInfo traceTAInfo __asm__("d_09cd8de0");
extern const CHBTraceInfo traceStationInfo __asm__("d_09cd8dec");
extern const CHBTraceInfo traceWaveband __asm__("d_09cd8df8");
extern const CHBTraceInfo traceStatus __asm__("d_09cd8e04");
extern const CHBTraceInfo traceEvent __asm__("d_09cd8e10");
extern const CHBTraceInfo traceAudioFocus __asm__("d_09cd8e1c");
extern const CHBTraceInfo traceNotification __asm__("d_09cd8e28");
extern const char unitKHz[] __asm__("s_0948f3b4");
extern const char textStopped[] __asm__("s_0948f3b8");
extern const char textRunning[] __asm__("s_0948f3c0");
extern const char msgATStationsTriggerState[] __asm__("s_0948f3c8");
extern const char msgFrequencyFixDiffers[] __asm__("s_0948f3f0");
extern const char msgRegionModeDiffers[] __asm__("s_0948f400");
extern const char msgTrafficSwitchDiffers[] __asm__("s_0948f40c");
extern const char msgWavebandDiffers[] __asm__("s_0948f41c");
extern const char msgFrequencyDiffers[] __asm__("s_0948f42c");
extern const char msgNotificationComplete[] __asm__("s_0948f438");
extern const char msgDTStationsTriggerState[] __asm__("s_0948f46c");
extern const char msgRadiotextText[] __asm__("s_0948f494");
extern const char msgTAInfoText[] __asm__("s_0948f4bc");
extern const char msgWavebandValues[] __asm__("s_0948f4dc");
extern const char msgUnknownSource[] __asm__("s_0948f510");
extern const char msgStepWaveband[] __asm__("s_0948f538");
extern const char msgStationInfoState[] __asm__("s_0948f560");
extern const char msgRequestedWaveband[] __asm__("s_0948f57c");
extern const char msgPty31EnabledDiffers[] __asm__("s_0948f594");
extern const char msgPty31SwitchEnabledDiffers[] __asm__("s_0948f5e4");
extern const char msgPty31EscapeEnabledDiffers[] __asm__("s_0948f638");
extern const char msgTpStatusEnabledDiffers[] __asm__("s_0948f68c");
extern const char msgDttpSelectionEnabledDiffers[] __asm__("s_0948f6e0");
extern const char msgRadiotextEnabledDiffers[] __asm__("s_0948f738");
extern const char msgPty31EnabledDisabled[] __asm__("s_0948f784");
extern const char msgPty31SwitchEnabledDisabled[] __asm__("s_0948f7d4");
extern const char msgPty31EscapeEnabledDisabled[] __asm__("s_0948f828");
extern const char msgTpStatusEnabledDisabled[] __asm__("s_0948f87c");
extern const char msgDttpSelectionEnabledDisabled[] __asm__("s_0948f8cc");
extern const char msgRadiotextEnabledDisabled[] __asm__("s_0948f924");
extern const char msgBlockName[] __asm__("s_0948f970");
extern const char msgBlockNameMissing[] __asm__("s_0948f98c");
extern const char textTried[] __asm__("d_0948f9b8");
extern const char textUntried[] __asm__("d_0948f9bc");
extern const char msgInstance[] __asm__("s_0948f9c0");
extern const char msgNextInstance[] __asm__("s_0948f9c8");
extern const char msgBlockFound[] __asm__("s_0948f9e4");
extern const char msgInstanceMissing[] __asm__("s_0948fa0c");
extern const char msgFocusLost[] __asm__("s_0948fa30");
extern const char msgFocusTA[] __asm__("s_0948fa90");
extern const char msgFocusPTY31[] __asm__("s_0948fadc");
extern const char msgATWavebandStatus[] __asm__("s_0948fb58");
extern const char msgATPIError[] __asm__("s_0948fb6c");
extern const char msgATStationInfoStatus[] __asm__("s_0948fb78");
extern const char msgATSeekStatus[] __asm__("s_0948fb90");
extern const char msgATPTYSeekStatus[] __asm__("s_0948fba0");
extern const char msgTPSwitchStatus[] __asm__("s_0948fbb4");
extern const char msgPTY31SwitchStatus[] __asm__("s_0948fbc4");
extern const char msgRDSSwitchStatus[] __asm__("s_0948fbd8");
extern const char msgREGStatus[] __asm__("s_0948fbec");
extern const char msgStereoStatusStatus[] __asm__("s_0948fbf8");
extern const char msgTPStatusStatus[] __asm__("s_0948fc0c");
extern const char msgDTTPSelectionStatus[] __asm__("s_0948fc1c");
extern const char msgAutostoreResult[] __asm__("s_0948fc34");
extern const char msgTAInfoStatus[] __asm__("s_0948fc48");
extern const char msgPTY31MessageStatus[] __asm__("s_0948fc58");
extern const char msgTAMessageStatus[] __asm__("s_0948fc6c");
extern const char msgATRegionCodeStatus[] __asm__("s_0948fc80");
extern const char msgATRegionCodeInfoStatus[] __asm__("s_0948fc94");
extern const char msgATStationsTriggerStatus[] __asm__("s_0948fcac");
extern const char msgATStationsStatus[] __asm__("s_0948fcc8");
extern const char msgATPresetsFreqStatus[] __asm__("s_0948fcdc");
extern const char msgDTStationsTriggerStatus[] __asm__("s_0948fcf4");
extern const char msgDTStationsFreqStatus[] __asm__("s_0948fd10");
extern const char msgATLastSituationStatus[] __asm__("s_0948fd28");
extern const char msgATHDLastSituationHDStatus[] __asm__("s_0948fd40");
extern const char msgRadiotextStatus[] __asm__("s_0948fd5c");
extern const char msgATForceCommonFrequencyDCStatus[] __asm__("s_0948fd70");
extern const char msgTestDataStatus[] __asm__("s_0948fd94");
extern const char msgAntennaSwitchStatus[] __asm__("s_0948fda4");
extern const char msgATPowerSupplyAntennaDCResultError[] __asm__("s_0948fdbc");
extern const char msgATPowerSupplyAntennaDCStatus[] __asm__("s_0948fde4");
extern const char msgDiversityModeStatus[] __asm__("s_0948fe04");
extern const char msgATEngModeInfoDCStatus[] __asm__("s_0948fe1c");
extern const char msgDiagSwitchStatus[] __asm__("s_0948fe34");
extern const char msgDiagFieldStrengthStatus[] __asm__("s_0948fe48");
extern const char msgDiagFrequencyStatus[] __asm__("s_0948fe64");
extern const char msgDiagAntennaStateStatus[] __asm__("s_0948fe7c");
extern const char msgDiagAntennaSwitchStatus[] __asm__("s_0948fe94");
extern const char msgAntennaAvailabilityStatus[] __asm__("s_0948feb0");
extern const char msgSeekThresholdsStatus[] __asm__("s_0948fecc");
extern const char msgATShortTermAntennaDiagnosticsDCResultError[] __asm__("s_0948fee4");
extern const char msgTunerOccupiedStateStatus[] __asm__("s_0948ff14");
extern const char msgHDStationInfoStatus[] __asm__("s_0948ff30");
extern const char msgHDBlendingStatus[] __asm__("s_0948ff48");
extern const char msgHDStatusStatus[] __asm__("s_0948ff5c");
extern const char msgATHDGerneralInfoDCStatus[] __asm__("s_0948ff6c");
extern const char msgATHDMetaDataDCStatus[] __asm__("s_0948ff88");
extern const char msgHDSwitchStatus[] __asm__("s_0948ffa0");
extern const char msgATHDAudioTypeDCStatus[] __asm__("s_0948ffb0");
extern const char msgHDStationSelectResultError[] __asm__("s_0948ffc8");
extern const char msgATHDSelectProgramServiceDCResultAckErrorAck[] __asm__("s_0948ffe8");
extern const char msgATHDCurrentProgramServiceDCStatus[] __asm__("s_09490018");
extern const char msgATHDBlendingSettingsDCStatus[] __asm__("s_0949003c");
extern const char msgTMCStatusStatus[] __asm__("s_0949005c");
extern const char msgFBlockNameDCStatus[] __asm__("s_09490070");
extern const char msgDiagPMBusCommandStatus[] __asm__("s_09490088");
extern const char msgUnknownFunction[] __asm__("s_094900a0");
extern const char msgConnected[] __asm__("s_094900c4");
extern const char msgTunerConnected[] __asm__("s_094900e8");
extern const char msgQueryBlockName[] __asm__("s_09490104");
extern const char msgDisconnected[] __asm__("s_0949011c");
extern const char msgInternalError[] __asm__("s_0949013c");
extern const char msgStatusTimeout[] __asm__("s_09490174");
extern const char msgGetRegionCodeInfo[] __asm__("s_0949019c");
extern const char msgGetPTY31Switch[] __asm__("s_094901dc");
extern const char msgGetLastSituation[] __asm__("s_09490218");
extern const char msgMethodTimeout[] __asm__("s_09490258");
extern const char msgNotificationTimeout[] __asm__("s_09490280");
extern const char msgInstancesChanged[] __asm__("s_094902ac");
extern const char msgUnknownReason[] __asm__("s_094902c0");
extern const char msgFocusWaveband[] __asm__("s_094902e8");
extern const char msgFocusLostWaveband[] __asm__("s_09490344");
extern const int testDataHDStatus __asm__("d_0948f29c");
extern int tunerConnected __asm__("d_09a33528");
extern const char msgStartSource[] __asm__("s_094903a0");
extern const char msgPauseSource[] __asm__("s_094903bc");
extern const char msgAudibleSource[] __asm__("s_094903d8");
extern const char msgStopSource[] __asm__("s_094903f8");
extern const char msgUnknownResponse[] __asm__("s_0949042c");

void hbLog(int channel, int level, const char *format, ...) __asm__("FUN_08082e60");

static inline CMostEventClient *eventClient(CGAMFMTunerDevCtrl *client)
{
    return client;
}

static inline int isAudioAvailable(int state, const CTunerReadyFlag &ready)
{
    int available = 0;
    if (state == 2 && ready.isSet())
        available = 1;
    return available;
}

inline void CTunerMasterFSM::connect(int useRegionCode, int audioManagementReady)
{
    deviceConnected(useRegionCode, audioManagementReady);
}

inline void CTunerMasterFSM::regionCodeInfo(int audioManagementReady)
{
    deviceRegionCodeInfo(audioManagementReady);
}

static inline int hasTunerRegion(const CGAMFMTunerConfig &config, int region)
{
    if (config.hasRegion(region))
        return 1;
    return 0;
}

CHBString STunerDistance::toString() const
{
    CHBString text;
    if (m_hasDistance)
        text.format(msgDistance, m_distance);
    CHBString bargraph;
    if (m_hasBargraph)
        bargraph.format(msgBargraph, m_bargraph);
    text += bargraph;
    text.trim();
    return text;
}

void CGAMFMTunerDevCtrl::initializeNotifications()
{
    for (unsigned i = 0; i < NOTIFICATION_COUNT; i++)
        m_notifications[i] = 0;
    m_notifications[9] = m_config.isRadiotextEnabled() ^ 1;
    m_notifications[2] = m_config.isPTY31Enabled() ^ 1;
    m_notifications[5] = m_config.isPTY31SwitchEnabled() ^ 1;
    m_notifications[16] = m_config.isStereoStatusEnabled() ^ 1;
    m_notifications[3] = m_config.isTPStatusEnabled() ^ 1;
    m_notifications[6] = m_config.isDTTPSelectionEnabled() ^ 1;
    m_notifications[23] = m_config.isTMCStatusEnabled() ^ 1;
    m_notifications[11] = m_config.isPTYSeekEnabled() ^ 1;
    if (m_config.isDirectControl())
        m_notifications[24] = 1;
    else
        m_notifications[14] = 1;
    m_notifications[17] = 1;
    m_notifications[18] = 1;
    m_notifications[19] = 1;
    m_notifications[20] = 1;
    m_notifications[21] = 1;
    m_notifications[22] = 1;
}

void CGAMFMTunerDevCtrl::initializeProfileParts()
{
    for (unsigned i = 0; i < PROFILE_PART_COUNT; i++)
        m_profileParts[i] = 2;
}

void CGAMFMTunerDevCtrl::initializeStateMachines()
{
    m_requestFSM.initialize();
    m_masterFSM.initialize();
    m_masterFSM.start();
    m_pty31FSM.initialize();
    m_taFSM.initialize();
    m_switchFSM.initialize();
    m_informationFSM.initialize();
    m_exclusiveFSM.initialize();
    m_engineeringFSM.initialize();
    m_requestFSM.setAnnouncement(0);
    m_exclusiveFSM.setWaveband(-1);
    m_exclusiveFSM.setStation(STunerStation());
    m_engineeringFSM.setEnabled(0);
    connect();
}

void CGAMFMTunerDevCtrl::registerFunctions()
{
    CHBTrace trace(&traceRegister);
    m_informationHandler.setDevice(m_device);
    m_pty31Handler.setDevice(m_device);
    m_taHandler.setDevice(m_device);
    m_switchHandler.setDevice(m_device);
    m_stationHandler.setDevice(m_device);
    m_exclusiveHandler.setDevice(m_device);
    m_engineeringHandler.setDevice(m_device);
    if (m_config.isDynamicConfiguration()) {
        trace.info(msgDynamic);
        m_device->setNotificationCheck(1);
    }
    if (m_config.arePresetsEnabled()) {
        unsigned char count = m_config.m_presetCount;
        m_device->getATPresetsFreq()->requestWindow(count);
    } else {
        unsigned char count = m_config.m_stationCount;
        m_device->getATStations()->requestWindow(count);
    }
    if (m_config.isDirectControl()) {
        unsigned char count = m_config.m_stationArraySize;
        m_device->getDTStationsDC()->requestWindow(count);
    } else {
        unsigned char count = m_config.m_stationArraySize;
        m_device->getDTStationsFreq()->requestWindow(count);
    }
    m_device->getAntennaAvailability()->addListener(*this);
    m_device->getAntennaSwitch()->addListener(*this);
    m_device->getATLastSituation()->addListener(*this);
    m_device->getATRegionCodeInfo()->addListener(*this);
    m_device->getATSeek()->addListener(*this);
    m_device->getATStationInfo()->addListener(*this);
    m_device->getATWaveband()->addListener(*this);
    m_device->getAutostore()->addListener(*this);
    m_device->getDiagAntennaState()->addListener(*this);
    m_device->getDiagAntennaSwitch()->addListener(*this);
    m_device->getDiagFieldStrength()->addListener(*this);
    m_device->getDiagFrequency()->addListener(*this);
    m_device->getDiagPMBusCommand()->addListener(*this);
    m_device->getDiagSwitch()->addListener(*this);
    m_device->getDTStationsFreq()->addListener(*this);
    m_device->getDTStationsDC()->addListener(*this);
    m_device->getRDSSwitch()->addListener(*this);
    m_device->getREG()->addListener(*this);
    m_device->getSeekThresholds()->addListener(*this);
    m_device->getTAInfo()->addListener(*this);
    m_device->getTAMessage()->addListener(*this);
    m_device->getTestData()->addListener(*this);
    m_device->getTPSwitch()->addListener(*this);
    if (m_config.getStationsTriggerMode() == 1) {
        m_device->getDTStationsTrigger()->addListener(*this);
    } else if (m_config.getStationsTriggerMode() == 2) {
        m_device->getStationsUpdate()->addListener(*this);
    } else if (m_config.getStationsTriggerMode() == 3) {
        m_device->getDTStationsTrigger()->addListener(*this);
        m_device->getStationsUpdate()->addListener(*this);
    }
    if (m_config.isPTY31Enabled())
        m_device->getPTY31Message()->addListener(*this);
    if (m_config.isPTY31SwitchEnabled())
        m_device->getPTY31Switch()->addListener(*this);
    if (m_config.isStereoStatusEnabled())
        m_device->getStereoStatus()->addListener(*this);
    if (m_config.isTPStatusEnabled())
        m_device->getTPStatus()->addListener(*this);
    if (m_config.isDTTPSelectionEnabled())
        m_device->getDTTPSelection()->addListener(*this);
    if (m_config.arePresetsEnabled())
        m_device->getATPresetsFreq()->addListener(*this);
    else
        m_device->getATStations()->addListener(*this);
    if (m_config.isStationsTriggerEnabled())
        m_device->getATStationsTrigger()->addListener(*this);
    if (m_config.isPTYSeekEnabled())
        m_device->getATPTYSeek()->addListener(*this);
    if (!m_config.isPISearchDisabled())
        m_device->getATPI()->addListener(*this);
    if (m_config.isRadiotextEnabled())
        m_device->getRadiotext()->addListener(*this);
    if (m_config.isHDTunerEnabled()) {
        if (m_config.isDirectControl()) {
            m_device->getATHDAudioTypeDC()->addListener(*this);
            m_device->getATHDBlendingSettings()->addListener(*this);
            m_device->getATHDCurrentProgramService()->addListener(*this);
            m_device->getATHDGeneralInfoDC()->addListener(*this);
            m_device->getATHDLastSituation()->addListener(*this);
            m_device->getATHDMetaDataDC()->addListener(*this);
            m_device->getATHDSelectProgramServiceDC()->addListener(*this);
        } else {
            m_device->getHDBlending()->addListener(*this);
            m_device->getHDStationInfo()->addListener(*this);
            m_device->getATHDAudioType()->addListener(*this);
            m_device->getHDStatus()->addListener(*this);
            m_device->getATHDMetaData()->addListener(*this);
        }
    }
    if (m_config.isTMCStatusEnabled())
        m_device->getTMCStatus()->addListener(*this);
    if (m_config.isDirectControl()) {
        m_device->getATEngModeInfoDC()->addListener(*this);
        m_device->getATForceCommonFrequency()->addListener(*this);
        m_device->getATPowerSupplyAntennaStatus()->addListener(*this);
        m_device->getATRegionCode()->addListener(*this);
        m_device->getATShortTermAntennaDiagnostics()->addListener(*this);
        m_device->getATPowerSupplyAntenna()->addListener(*this);
        m_device->getDiversityMode()->addListener(*this);
    } else {
        m_device->getATEngModeInfo()->addListener(*this);
    }
    if (m_config.isTunerOccupiedEnabled())
        m_device->getTunerOccupiedState()->addListener(*this);
}

void CGAMFMTunerDevCtrl::unregisterFunctions()
{
    m_device->getAntennaAvailability()->removeListener(*this);
    m_device->getAntennaSwitch()->removeListener(*this);
    m_device->getATEngModeInfoDC()->removeListener(*this);
    m_device->getATForceCommonFrequency()->removeListener(*this);
    m_device->getATHDAudioTypeDC()->removeListener(*this);
    m_device->getATHDBlendingSettings()->removeListener(*this);
    m_device->getATHDCurrentProgramService()->removeListener(*this);
    m_device->getATHDGeneralInfoDC()->removeListener(*this);
    m_device->getATHDLastSituation()->removeListener(*this);
    m_device->getATHDMetaDataDC()->removeListener(*this);
    m_device->getATHDSelectProgramServiceDC()->removeListener(*this);
    m_device->getATLastSituation()->removeListener(*this);
    m_device->getATPI()->removeListener(*this);
    m_device->getATPowerSupplyAntennaStatus()->removeListener(*this);
    m_device->getATPresetsFreq()->removeListener(*this);
    m_device->getATPTYSeek()->removeListener(*this);
    m_device->getATRegionCode()->removeListener(*this);
    m_device->getATRegionCodeInfo()->removeListener(*this);
    m_device->getATSeek()->removeListener(*this);
    m_device->getATShortTermAntennaDiagnostics()->removeListener(*this);
    m_device->getATStationInfo()->removeListener(*this);
    m_device->getATStations()->removeListener(*this);
    m_device->getATStationsTrigger()->removeListener(*this);
    m_device->getATPowerSupplyAntenna()->removeListener(*this);
    m_device->getATWaveband()->removeListener(*this);
    m_device->getAutostore()->removeListener(*this);
    m_device->getDiagAntennaState()->removeListener(*this);
    m_device->getDiagAntennaSwitch()->removeListener(*this);
    m_device->getDiagFieldStrength()->removeListener(*this);
    m_device->getDiagFrequency()->removeListener(*this);
    m_device->getDiagPMBusCommand()->removeListener(*this);
    m_device->getDiagSwitch()->removeListener(*this);
    m_device->getATEngModeInfo()->removeListener(*this);
    m_device->getDiversityMode()->removeListener(*this);
    m_device->getDTStationsFreq()->removeListener(*this);
    m_device->getDTStationsDC()->removeListener(*this);
    m_device->getDTStationsTrigger()->removeListener(*this);
    m_device->getDTTPSelection()->removeListener(*this);
    m_device->getFBlockName()->removeListener(*this);
    m_device->getHDBlending()->removeListener(*this);
    m_device->getHDStationInfo()->removeListener(*this);
    m_device->getATHDAudioType()->removeListener(*this);
    m_device->getHDStatus()->removeListener(*this);
    m_device->getATHDMetaData()->removeListener(*this);
    m_device->getPTY31Message()->removeListener(*this);
    m_device->getPTY31Switch()->removeListener(*this);
    m_device->getRadiotext()->removeListener(*this);
    m_device->getRDSSwitch()->removeListener(*this);
    m_device->getREG()->removeListener(*this);
    m_device->getSeekThresholds()->removeListener(*this);
    m_device->getStereoStatus()->removeListener(*this);
    m_device->getTAInfo()->removeListener(*this);
    m_device->getTAMessage()->removeListener(*this);
    m_device->getTestData()->removeListener(*this);
    m_device->getTMCStatus()->removeListener(*this);
    m_device->getTPStatus()->removeListener(*this);
    m_device->getTPSwitch()->removeListener(*this);
    m_device->getTunerOccupiedState()->removeListener(*this);
    m_device->removeClient(eventClient(this));
}

void CGAMFMTunerDevCtrl::checkHDTuner()
{
    CHBTrace trace(&traceCapabilities);
    const CHBString &name = m_device->getFBlockName()->m_name.getText();
    if (m_config.m_hdTunerEnabled && !*m_config.findHDTunerSupport(name)) {
        m_config.m_hdTunerEnabled = 0;
        trace.warning(msgHDTunerDisabled);
    }
}

int CGAMFMTunerDevCtrl::getWaveband()
{
    int waveband = m_waveband;
    if (m_device->getATWaveband()->m_waveband.getValue() == 1) {
        waveband = 0;
    } else if (m_device->getATWaveband()->m_waveband.getValue() == 2) {
        switch (m_device->getATWaveband()->m_subWavebandAM.getValue()) {
        case 1:
            waveband = 3;
            break;
        case 3:
            waveband = 2;
            break;
        case 5:
            waveband = 1;
            break;
        default:
            hbErrorMsg(2027, fileNameDevCtrl, msgUnknownWaveband);
            break;
        }
    } else if (m_device->getATWaveband()->m_waveband.getValue() == 4) {
        waveband = 4;
    }
    return waveband;
}

void CGAMFMTunerDevCtrl::storeLastSettings()
{
    switch (m_device->getREG()->m_mode.getValue()) {
    case 0:
        m_lastSettings.m_regionMode = 1;
        break;
    case 4:
        m_lastSettings.m_regionMode = 2;
        break;
    case 2:
        m_lastSettings.m_regionMode = 3;
        break;
    default:
        hbErrorMsg(845, fileNameDevCtrl, msgUnknownRegionMode);
        break;
    }
    m_lastSettings.m_frequencyFix = m_device->getRDSSwitch()->m_on.getValue() ^ 1;
    m_lastSettings.m_trafficSwitch = m_device->getTPSwitch()->m_on.getValue();
    m_lastSettings.m_waveband = getWaveband();
    const STunerFrequencies &frequencies = m_properties.getFrequencies();
    m_lastSettings.m_frequencyFM = frequencies.m_fm;
    m_lastSettings.m_frequencySW = frequencies.m_sw;
    m_lastSettings.m_frequencyLW = frequencies.m_lw;
    m_lastSettings.m_frequencyAM = frequencies.m_am;
    if (m_config.m_directControl) {
        if (m_device->getDiversityMode()->m_mode.getValue() == 1)
            m_lastSettings.m_diversityMode = 4;
        else
            m_lastSettings.m_diversityMode = 5;
    }
}

int CGAMFMTunerDevCtrl::isFrequencyValid(const int &waveband, const int &frequency)
{
    int valid = 1;
    int current = frequency;
    const int &value = current;
    switch (waveband) {
    case 0:
        if (!(m_region->m_fm.m_step && value <= m_region->m_fm.m_maximum && value >= m_region->m_fm.m_minimum &&
              (value - m_region->m_fm.m_minimum) % m_region->m_fm.m_step == 0))
            valid = 0;
        break;
    case 3:
        if (!(m_region->m_am.m_step && value <= m_region->m_am.m_maximum && value >= m_region->m_am.m_minimum &&
              (value - m_region->m_am.m_minimum) % m_region->m_am.m_step == 0))
            valid = 0;
        break;
    case 2:
        if (!(m_region->m_lw.m_step && value <= m_region->m_lw.m_maximum && value >= m_region->m_lw.m_minimum &&
              (value - m_region->m_lw.m_minimum) % m_region->m_lw.m_step == 0))
            valid = 0;
        break;
    case 1:
        if (!(m_region->m_sw.m_step && value <= m_region->m_sw.m_maximum && value >= m_region->m_sw.m_minimum &&
              (value - m_region->m_sw.m_minimum) % m_region->m_sw.m_step == 0))
            valid = 0;
        break;
    case 4:
        if (!(m_region->m_wb.m_step && value <= m_region->m_wb.m_maximum && value >= m_region->m_wb.m_minimum &&
              (value - m_region->m_wb.m_minimum) % m_region->m_wb.m_step == 0))
            valid = 0;
        break;
    case -1:
        valid = 1;
        break;
    default:
        hbErrorMsg(1900, fileNameDevCtrl, msgInvalidWaveband);
        break;
    }
    return valid;
}

void CGAMFMTunerDevCtrl::statusRegionCode()
{
    int state = m_audioManagement->getState();
    int current = 0;
    if (m_audioManagement->isReady() && state == 2)
        current = 1;
    int ready = current;
    STunerRegion &region = m_properties.getRegion();
    switch (m_device->getATRegionCode()->m_code.getValue()) {
    case 0:
        if (hasTunerRegion(m_config, 1)) {
            region = m_config.getRegion(1);
            m_masterFSM.deviceRegionCode(0, ready);
        } else {
            hbAssertFailed(1403, fileNameDevCtrl);
        }
        break;
    case 1:
        if (hasTunerRegion(m_config, 2)) {
            region = m_config.getRegion(2);
            m_masterFSM.deviceRegionCode(0, ready);
        } else {
            hbAssertFailed(1411, fileNameDevCtrl);
        }
        break;
    case 2:
        if (hasTunerRegion(m_config, 3)) {
            region = m_config.getRegion(3);
            m_masterFSM.deviceRegionCode(0, ready);
        } else {
            hbAssertFailed(1419, fileNameDevCtrl);
        }
        break;
    default:
        m_masterFSM.deviceRegionCode(1, ready);
        break;
    }
}

void CGAMFMTunerDevCtrl::statusRegionCodeInfo()
{
    CTunerRegionCodeInfoFunction *info = m_device->getATRegionCodeInfo();
    STunerRegion &region = m_properties.getRegion();
    if (info->m_stepFM.getValue()) {
        region.m_fm.m_minimum = info->m_minimumFM.getValue() / m_config.getRegionDivisor();
        region.m_fm.m_maximum = info->m_maximumFM.getValue() / m_config.getRegionDivisor();
        region.m_fm.m_step = info->m_stepFM.getValue() / m_config.getRegionDivisor();
    } else {
        region.m_fm.m_minimum = 0;
        region.m_fm.m_maximum = 0;
        region.m_fm.m_step = 0;
    }
    if (info->m_stepSW.getValue()) {
        region.m_sw.m_minimum = info->m_minimumSW.getValue() / m_config.getRegionDivisor();
        region.m_sw.m_maximum = info->m_maximumSW.getValue() / m_config.getRegionDivisor();
        region.m_sw.m_step = info->m_stepSW.getValue() / m_config.getRegionDivisor();
    } else {
        region.m_sw.m_minimum = 0;
        region.m_sw.m_maximum = 0;
        region.m_sw.m_step = 0;
    }
    if (info->m_stepLW.getValue()) {
        region.m_lw.m_minimum = info->m_minimumLW.getValue() / m_config.getRegionDivisor();
        region.m_lw.m_maximum = info->m_maximumLW.getValue() / m_config.getRegionDivisor();
        region.m_lw.m_step = info->m_stepLW.getValue() / m_config.getRegionDivisor();
    } else {
        region.m_lw.m_minimum = 0;
        region.m_lw.m_maximum = 0;
        region.m_lw.m_step = 0;
    }
    if (info->m_stepAM.getValue()) {
        region.m_am.m_minimum = info->m_minimumAM.getValue() / m_config.getRegionDivisor();
        region.m_am.m_maximum = info->m_maximumAM.getValue() / m_config.getRegionDivisor();
        region.m_am.m_step = info->m_stepAM.getValue() / m_config.getRegionDivisor();
    } else {
        region.m_am.m_minimum = 0;
        region.m_am.m_maximum = 0;
        region.m_am.m_step = 0;
    }
    if (info->m_weatherband.getValue() == 1 && m_config.hasRegion(2)) {
        region.m_wb = m_config.getRegion(2).m_wb;
    } else {
        region.m_wb.m_minimum = 0;
        region.m_wb.m_maximum = 0;
        region.m_wb.m_step = 0;
    }
    region.m_fm.m_unit = unitKHz;
    region.m_sw.m_unit = unitKHz;
    region.m_lw.m_unit = unitKHz;
    region.m_am.m_unit = unitKHz;
    region.m_wb.m_unit = unitKHz;
    int state = m_audioManagement->getState();
    const CTunerReadyFlag &ready = m_audioManagement->m_ready;
    m_masterFSM.regionCodeInfo(isAudioAvailable(state, ready));
    m_engineeringFSM.deviceRegionCode();
}

inline int CGAMFMTunerDevCtrl::isFirstStation(int position)
{
    CTunerStationsFunction *stations = m_device->getATStations();
    return stations->getPosition(stations->m_array, position) == 0;
}

void CGAMFMTunerDevCtrl::statusATStations(const STunerEvent &event)
{
    CHBTrace trace(&traceATStations);
    int position = event.m_data.m_parameter;
    if (!m_config.isStationsTriggerEnabled() || position == -1) {
        if (position == -1 || position == 0)
            m_exclusiveFSM.m_stationListPending = 1;
        if (position == -1 ||
            (position >= 0 && isFirstStation(position)) ||
            position == m_device->getATStations()->m_windowSize - 1) {
            CTunerStationsFunction *stations = m_device->getATStations();
            if (isStationListAM(stations->getPosition(stations->m_array, 0)))
                m_informationFSM.deviceStationListAM();
            m_exclusiveFSM.deviceStationList();
        }
    }
}

void CGAMFMTunerDevCtrl::statusATStationsTrigger()
{
    CHBTrace trace(&traceATStationsTrigger);
    trace.info(msgATStationsTriggerState, m_device->getATStationsTrigger()->m_trigger.isRunning(0) == 0 ? textStopped : textRunning);
    if (m_device->getATStationsTrigger()->m_trigger.isRunning(0)) {
        m_stationsUpdateAM = 1;
    } else if (m_stationsUpdateAM) {
        m_stationsUpdateAM = 0;
        CTunerStationsFunction *stations = m_device->getATStations();
        if (isStationListAM(stations->getPosition(stations->m_array, 0)))
            m_informationFSM.deviceStationListAM();
        m_exclusiveFSM.deviceStationList();
    }
}

int CGAMFMTunerDevCtrl::isProfileRestored()
{
    CHBTrace trace(&traceProfile);
    int restored = 1;
    initializeProfileParts();
    if (m_config.isDirectControl()) {
        m_profileParts[1] = 0;
        m_profileParts[2] = 0;
        m_profileParts[3] = 0;
        m_profileParts[4] = 0;
        if (m_lastSettings.m_diversityMode)
            m_profileParts[0] = 0;
        restored = 0;
    } else {
        if (m_lastSettings.m_frequencyFix != (m_device->getRDSSwitch()->m_on.getValue() ^ 1)) {
            m_profileParts[1] = 0;
            restored = 0;
            trace.info(msgFrequencyFixDiffers);
        }
        if ((m_lastSettings.m_regionMode == 2 && m_device->getREG()->m_mode.getValue() != 4) ||
            (m_lastSettings.m_regionMode == 1 && m_device->getREG()->m_mode.getValue() != 0) ||
            (m_lastSettings.m_regionMode == 3 && m_device->getREG()->m_mode.getValue() != 2)) {
            m_profileParts[2] = 0;
            restored = 0;
            trace.info(msgRegionModeDiffers);
        }
        if (m_lastSettings.m_trafficSwitch != m_device->getTPSwitch()->m_on.getValue()) {
            m_profileParts[3] = 0;
            restored = 0;
            trace.info(msgTrafficSwitchDiffers);
        }
        if (m_lastSettings.m_waveband != m_waveband) {
            m_profileParts[5] = 0;
            restored = 0;
            trace.info(msgWavebandDiffers);
        }
        int validFM = isFrequencyValid(0, m_lastSettings.m_frequencyFM) == 1;
        if (!validFM)
            m_lastSettings.m_frequencyFM = -1;
        int validSW = isFrequencyValid(1, m_lastSettings.m_frequencySW) == 1;
        if (!validSW)
            m_lastSettings.m_frequencySW = -1;
        int validLW = isFrequencyValid(2, m_lastSettings.m_frequencyLW) == 1;
        if (!validLW)
            m_lastSettings.m_frequencyLW = -1;
        int validAM = isFrequencyValid(3, m_lastSettings.m_frequencyAM) == 1;
        if (!validAM)
            m_lastSettings.m_frequencyAM = -1;
        int frequencyFM = m_lastSettings.m_frequencyFM == (unsigned)-1 ? m_region->m_fm.m_minimum : m_lastSettings.m_frequencyFM;
        int frequencySW = m_lastSettings.m_frequencySW == (unsigned)-1 ? m_region->m_sw.m_minimum : m_lastSettings.m_frequencySW;
        int frequencyLW = m_lastSettings.m_frequencyLW == (unsigned)-1 ? m_region->m_lw.m_minimum : m_lastSettings.m_frequencyLW;
        int frequencyAM = m_lastSettings.m_frequencyAM == (unsigned)-1 ? m_region->m_am.m_minimum : m_lastSettings.m_frequencyAM;
        int lastFM = m_device->getATLastSituation()->m_frequencyFM.getValue() / m_config.getLastSituationDivisor();
        int lastSW = m_device->getATLastSituation()->m_frequencySW.getValue() / m_config.getLastSituationDivisor();
        int lastLW = m_device->getATLastSituation()->m_frequencyLW.getValue() / m_config.getLastSituationDivisor();
        int lastAM = m_device->getATLastSituation()->m_frequencyAM.getValue() / m_config.getLastSituationDivisor();
        if ((frequencyFM != lastFM || frequencySW != lastSW || frequencyLW != lastLW || frequencyAM != lastAM) != 0) {
            m_profileParts[4] = 0;
            restored = 0;
            trace.info(msgFrequencyDiffers);
        }
    }
    return restored;
}

inline int CGAMFMTunerDevCtrl::areNotificationsComplete() const
{
    for (unsigned i = 0; i < NOTIFICATION_COUNT; i++) {
        if (!m_notifications[i])
            return 0;
    }
    return 1;
}

void CGAMFMTunerDevCtrl::notificationReceived(const int &notification)
{
    CHBTrace trace(&traceNotification);
    if (!m_notifications[notification]) {
        m_notifications[notification] = 1;
        if (areNotificationsComplete()) {
            if (m_profileState == 1)
                m_profileState = isProfileRestored() ? 0 : 2;
            m_masterFSM.deviceNotificationComplete(m_profileState == 2);
            trace.info(msgNotificationComplete);
        }
    }
}

inline int CGAMFMTunerDevCtrl::isFirstDTStation(int position)
{
    if (m_config.isDirectControl()) {
        CTunerDTStationsDCFunction *stations = m_device->getDTStationsDC();
        return stations->getPosition(stations->m_array, position) == 0;
    }
    CTunerDTStationsFunction *stations = m_device->getDTStationsFreq();
    return stations->getPosition(stations->m_array, position) == 0;
}

void CGAMFMTunerDevCtrl::statusDTStations(const STunerEvent &event)
{
    CHBTrace trace(&traceDTStations);
    int position = event.m_data.m_parameter;
    if (position == -1 || position == 0)
        notificationReceived(15);
    if (!m_config.getStationsTriggerMode()) {
        if ((position >= 0 && isFirstDTStation(position)) || position == -1)
            m_informationFSM.deviceStationListFM();
    }
}

void CGAMFMTunerDevCtrl::statusDTStationsTrigger()
{
    CHBTrace trace(&traceDTStationsTrigger);
    trace.info(msgDTStationsTriggerState, m_device->getDTStationsTrigger()->m_trigger.isRunning(0) == 0 ? textStopped : textRunning);
    if (m_device->getDTStationsTrigger()->m_trigger.isRunning(0)) {
        m_stationsUpdateFM = 1;
        notificationReceived(15);
    } else if (m_stationsUpdateFM) {
        m_stationsUpdateFM = 0;
        m_informationFSM.deviceStationListFM();
    }
}

inline int CGAMFMTunerDevCtrl::isFirstPreset(const int &position)
{
    CTunerPresetsFunction *presets = m_device->getATPresetsFreq();
    return presets->getPosition(presets->m_array, position) == 0;
}

void CGAMFMTunerDevCtrl::statusATPresets(const STunerEvent &event)
{
    CHBTrace trace(&traceATPresets);
    int current = event.m_data.m_parameter;
    const int &position = current;
    if (position == -1 || position == 0)
        m_exclusiveFSM.m_stationListPending = 1;
    if (position == -1 ||
        (position >= 0 && isFirstPreset(position)) ||
        position == m_device->getATPresetsFreq()->m_windowSize - 1) {
        if (position <= 0)
            notificationReceived(14);
        m_exclusiveFSM.deviceStationList();
    }
}

void CGAMFMTunerDevCtrl::statusTAMessage()
{
    notificationReceived(1);
    m_taFSM.deviceAnnouncementState(m_device->getTAMessage()->m_on.getValue());
    m_exclusiveFSM.deviceAnnouncement(m_properties.getAnnouncement() != 0);
}

void CGAMFMTunerDevCtrl::statusPTY31Message()
{
    notificationReceived(2);
    m_pty31FSM.deviceAnnouncementState(m_device->getPTY31Message()->m_on.getValue());
    m_exclusiveFSM.deviceAnnouncement(m_properties.getAnnouncement() != 0);
}

void CGAMFMTunerDevCtrl::statusRadiotext()
{
    CHBTrace trace(&traceRadiotext);
    trace.info(msgRadiotextText, m_device->getRadiotext()->m_text.getText().c_str(),
               m_device->getRadiotext()->m_title.getText().c_str());
    notificationReceived(9);
    m_informationFSM.deviceRadiotext();
}

void CGAMFMTunerDevCtrl::statusTAInfo()
{
    CHBTrace trace(&traceTAInfo);
    trace.info(msgTAInfoText, m_device->getTAInfo()->m_text.getText().c_str());
    notificationReceived(0);
    m_informationFSM.deviceTAInfo();
}

void CGAMFMTunerDevCtrl::statusPTYSeek()
{
    notificationReceived(11);
    if (m_device->getATPTYSeek()->m_mode.getValue() == 0)
        m_exclusiveFSM.deviceSeek(0);
    else
        m_exclusiveFSM.deviceSeek(1);
}

void CGAMFMTunerDevCtrl::statusSeek()
{
    notificationReceived(10);
    if (m_device->getATSeek()->m_mode.getValue() == 0)
        m_exclusiveFSM.deviceSeek(0);
    else
        m_exclusiveFSM.deviceSeek(1);
}

inline int CGAMFMTunerDevCtrl::areProfilePartsComplete(unsigned first) const
{
    for (unsigned i = first; i < PROFILE_PART_COUNT; i++) {
        if (m_profileParts[i] != 2)
            return 0;
    }
    return 1;
}

void CGAMFMTunerDevCtrl::profilePartReceived(const int &part)
{
    if (m_profileState && m_profileParts[part] == 1) {
        m_profileParts[part] = 2;
        if (areProfilePartsComplete(part + 1)) {
            if (m_profileState == 1) {
                if (isProfileRestored()) {
                    m_profileState = 0;
                } else {
                    m_profileState = 2;
                    m_masterFSM.deviceProfile();
                }
            } else {
                m_profileState = 0;
            }
            if (!m_profileState)
                m_masterFSM.deviceProfileComplete();
        } else {
            m_masterFSM.deviceProfile();
        }
    }
}

void CGAMFMTunerDevCtrl::statusWaveband()
{
    CHBTrace trace(&traceWaveband);
    int waveband = m_device->getATWaveband()->m_waveband.getValue();
    int subWavebandFM = m_device->getATWaveband()->m_subWavebandFM.getValue();
    int subWavebandAM = m_device->getATWaveband()->m_subWavebandAM.getValue();
    trace.info(msgWavebandValues, waveband, subWavebandFM, subWavebandAM);
    m_waveband = getWaveband();
    if (m_exclusiveFSM.getWaveband() == -1)
        m_exclusiveFSM.setWaveband(m_waveband);
    notificationReceived(12, 5);
    m_exclusiveFSM.deviceWaveband(m_waveband, m_properties.getAnnouncement() != 0);
    int frequency = m_device->getATStationInfo()->m_frequency.getValue();
    int valid = isFrequencyValid(m_exclusiveFSM.getWaveband(), frequency);
    m_exclusiveFSM.stationAlreadyUpdated(valid);
    if (valid && m_config.m_checkFrequency)
        m_properties.resetStation();
}

void CGAMFMTunerDevCtrl::startStateMachines()
{
    m_informationFSM.start();
    m_pty31FSM.start();
    m_taFSM.start();
    m_switchFSM.start();
    m_exclusiveFSM.start();
    m_engineeringFSM.start();
    m_taFSM.deviceAnnouncementState(m_device->getTAMessage()->m_on.getValue());
}

void CGAMFMTunerDevCtrl::resetStateMachines()
{
    m_properties.setDeviceState(0);
    m_properties.setProfileState(0);
    m_properties.setAvailable(0);
    m_informationFSM.reset();
    m_pty31FSM.reset();
    m_taFSM.reset();
    m_switchFSM.reset();
    m_exclusiveFSM.reset();
    m_engineeringFSM.reset();
    m_requestFSM.reset();
}

int CGAMFMTunerDevCtrl::isRequestAborting(const int &type)
{
    int aborting = 1;
    switch (m_requestHandler.m_running) {
    case 4:
        aborting = m_config.getAbortExclusive(type);
        break;
    case 6:
        aborting = 0;
        if (type != 6)
            aborting = m_config.getAbortWaveband(type);
        break;
    }
    return aborting;
}

void CGAMFMTunerDevCtrl::requestWaveband(const int &waveband)
{
    STunerRequest request;
    request.m_type = 5;
    request.m_waveband = waveband;
    m_requestFSM.request(request, m_config.getAbortAnnouncement(5), isRequestAborting(request.m_type));
}

int CGAMFMTunerDevCtrl::audioSourceToWaveband(const int &source)
{
    int waveband = 0;
    if (m_config.getSourceFM() == source)
        waveband = 0;
    else if (m_config.getSourceSW() == source)
        waveband = 1;
    else if (m_config.getSourceLW() == source)
        waveband = 2;
    else if (m_config.getSourceAM() == source)
        waveband = 3;
    else if (m_config.getSourceWB() == source)
        waveband = 4;
    else
        hbErrorMsg(2079, fileNameDevCtrl, msgUnknownSource);
    return waveband;
}

int CGAMFMTunerDevCtrl::frequencyStep(const int &steps)
{
    int frequency = m_device->getATStationInfo()->m_frequency.getValue();
    switch (m_waveband) {
    case 0:
        frequency += steps * m_region->m_fm.m_step;
        if (frequency > m_region->m_fm.m_maximum)
            frequency = m_region->m_fm.m_minimum;
        else if (frequency < m_region->m_fm.m_minimum)
            frequency = m_region->m_fm.m_maximum;
        break;
    case 1:
        frequency += steps * m_region->m_sw.m_step;
        if (frequency > m_region->m_sw.m_maximum)
            frequency = m_region->m_sw.m_minimum;
        else if (frequency < m_region->m_sw.m_minimum)
            frequency = m_region->m_sw.m_maximum;
        break;
    case 2:
        frequency += steps * m_region->m_lw.m_step;
        if (frequency > m_region->m_lw.m_maximum)
            frequency = m_region->m_lw.m_minimum;
        else if (frequency < m_region->m_lw.m_minimum)
            frequency = m_region->m_lw.m_maximum;
        break;
    case 3:
        frequency += steps * m_region->m_am.m_step;
        if (frequency > m_region->m_am.m_maximum)
            frequency = m_region->m_am.m_minimum;
        else if (frequency < m_region->m_am.m_minimum)
            frequency = m_region->m_am.m_maximum;
        break;
    case 4:
        frequency += steps * m_region->m_wb.m_step;
        if (frequency > m_region->m_wb.m_maximum)
            frequency = m_region->m_wb.m_minimum;
        else if (frequency < m_region->m_wb.m_minimum)
            frequency = m_region->m_wb.m_maximum;
        break;
    default:
        hbErrorMsg(2506, fileNameDevCtrl, msgStepWaveband);
        break;
    }
    return frequency;
}

int CGAMFMTunerDevCtrl::isTuned(const STunerStation &station)
{
    int tuned = 0;
    if (station.m_frequency) {
        if (!station.m_programId.m_value)
            tuned = station.m_frequency == (int)m_device->getATStationInfo()->m_frequency.getValue();
        else {
            int programId = m_device->getATStationInfo()->m_programId.getValue();
            int regional = m_device->getREG()->m_mode.getValue() != 0;
            tuned = station.m_programId.matches(programId, regional);
        }
    }
    return tuned;
}

void CGAMFMTunerDevCtrl::statusStationInfo()
{
    CHBTrace trace(&traceStationInfo);
    int announcement = m_properties.getAnnouncement() != 0;
    const char *name = m_device->getATStationInfo()->m_name.getText().c_str();
    unsigned frequency = m_device->getATStationInfo()->m_frequency.getValue();
    unsigned char quality = m_device->getATStationInfo()->m_quality.getValue();
    trace.info(msgStationInfoState, name, frequency, quality);
    notificationReceived(8);
    m_informationFSM.deviceStationInfo(m_properties.getAnnouncement() & 1);
    m_exclusiveFSM.deviceStationInfo(announcement);
    if (!m_config.m_piSearchDisabled) {
        int programId = m_device->getATStationInfo()->m_programId.getValue();
        if (!programId || isTuned(m_exclusiveFSM.getTunedStation()))
            m_exclusiveFSM.devicePITuned();
    }
    trace.info(msgRequestedWaveband, m_exclusiveFSM.getWaveband(), m_device->getATStationInfo()->m_frequency.getValue());
    if (isTuned(m_exclusiveFSM.getStation()))
        requestStationUpdate();
    if (isFrequencyValid(m_exclusiveFSM.getWaveband(), m_device->getATStationInfo()->m_frequency.getValue()))
        m_exclusiveFSM.deviceWaveband(m_exclusiveFSM.getWaveband(), announcement);
    }

void CGAMFMTunerDevCtrl::checkCapabilities()
{
    CHBTrace trace(&traceCapabilities);
    CTunerFunctionIdList functionIds = m_device->getFunctionIds();
    CGAMFMTunerConfig config;
    config.m_pty31Enabled = functionIds.find(m_device->getPTY31Message()->id()) != -1;
    config.m_pty31SwitchEnabled = functionIds.find(m_device->getPTY31Switch()->id()) != -1;
    config.m_pty31EscapeEnabled = functionIds.find(m_device->getPTY31Escape()->id()) != -1;
    config.m_tpStatusEnabled = functionIds.find(m_device->getTPStatus()->id()) != -1;
    config.m_dttpSelectionEnabled = functionIds.find(m_device->getDTTPSelection()->id()) != -1;
    config.m_radiotextEnabled = functionIds.find(m_device->getRadiotext()->id()) != -1;
    if (m_config.m_pty31Enabled != config.m_pty31Enabled)
        trace.warning(msgPty31EnabledDiffers);
    if (m_config.m_pty31SwitchEnabled != config.m_pty31SwitchEnabled)
        trace.warning(msgPty31SwitchEnabledDiffers);
    if (m_config.m_pty31EscapeEnabled != config.m_pty31EscapeEnabled)
        trace.warning(msgPty31EscapeEnabledDiffers);
    if (m_config.m_tpStatusEnabled != config.m_tpStatusEnabled)
        trace.warning(msgTpStatusEnabledDiffers);
    if (m_config.m_dttpSelectionEnabled != config.m_dttpSelectionEnabled)
        trace.warning(msgDttpSelectionEnabledDiffers);
    if (m_config.m_radiotextEnabled != config.m_radiotextEnabled)
        trace.warning(msgRadiotextEnabledDiffers);
    if (m_config.m_pty31Enabled && !config.m_pty31Enabled) {
        m_config.m_pty31Enabled = 0;
        trace.warning(msgPty31EnabledDisabled);
    }
    if (m_config.m_pty31SwitchEnabled && !config.m_pty31SwitchEnabled) {
        m_config.m_pty31SwitchEnabled = 0;
        trace.warning(msgPty31SwitchEnabledDisabled);
    }
    if (m_config.m_pty31EscapeEnabled && !config.m_pty31EscapeEnabled) {
        m_config.m_pty31EscapeEnabled = 0;
        trace.warning(msgPty31EscapeEnabledDisabled);
    }
    if (m_config.m_tpStatusEnabled && !config.m_tpStatusEnabled) {
        m_config.m_tpStatusEnabled = 0;
        trace.warning(msgTpStatusEnabledDisabled);
    }
    if (m_config.m_dttpSelectionEnabled && !config.m_dttpSelectionEnabled) {
        m_config.m_dttpSelectionEnabled = 0;
        trace.warning(msgDttpSelectionEnabledDisabled);
    }
    if (m_config.m_radiotextEnabled && !config.m_radiotextEnabled) {
        m_config.m_radiotextEnabled = 0;
        trace.warning(msgRadiotextEnabledDisabled);
    }
}

void CGAMFMTunerDevCtrl::deviceConnected()
{
    if (m_config.isDirectControl()) {
        m_device->getATEngModeInfoDC()->setFunctionId(0xe00);
        m_device->getATEngModeInfo()->setFunctionId(0xe01);
        m_device->getATEngModeInfoDC()->setFunctionId(0xcb0);
        m_device->getDTStationsDC()->setFunctionId(0xe00);
        m_device->getDTStationsFreq()->setFunctionId(0xe02);
        m_device->getDTStationsDC()->setFunctionId(0xc17);
        if (m_config.isHDTunerEnabled()) {
            m_device->getATHDGeneralInfoDC()->setFunctionId(0xca0);
            m_device->getATHDMetaDataDC()->setFunctionId(0xe00);
            m_device->getATHDMetaData()->setFunctionId(0xe04);
            m_device->getATHDMetaDataDC()->setFunctionId(0xca1);
            m_device->getATHDAudioTypeDC()->setFunctionId(0xe00);
            m_device->getATHDAudioType()->setFunctionId(0xe05);
            m_device->getATHDAudioTypeDC()->setFunctionId(0xca2);
            m_device->getATHDSelectProgramServiceDC()->setFunctionId(0xca3);
        }
    }
    if (m_config.isBlockNameQueried() && m_config.m_blocks.m_count)
        checkHDTuner();
    if (m_config.isDynamicConfiguration())
        checkCapabilities();
    int state = m_audioManagement->getState();
    const CTunerReadyFlag &ready = m_audioManagement->m_ready;
    m_masterFSM.connect(m_config.isDirectControl(), isAudioAvailable(state, ready));
}

void CGAMFMTunerDevCtrl::statusBlockName()
{
    CHBTrace trace(&traceBlockName);
    trace.info(msgBlockName, m_device->getFBlockName()->m_name.getText().c_str(), m_device->instanceId());
    if (m_properties.getBlockName().length() == 0) {
        trace.info(msgBlockNameMissing);
    } else {
        int index = m_instances.find(m_device->instanceId());
        if (index != -1) {
            m_tried[index] = 1;
            if (m_device->getFBlockName()->m_name.getText() != m_properties.getBlockName()) {
                int next = -1;
                for (int i = 0; i < m_instances.count(); i++) {
                    if (!m_tried[i] && next == -1)
                        next = i;
                    trace.info(msgInstance, m_instances[i], m_tried[i] ? textTried : textUntried);
                }
                m_device->getFBlockName()->removeListener(*this);
                m_device->removeClient(eventClient(this));
                if (next != -1) {
                    unsigned char &instance = m_instances[next];
                    trace.info(msgNextInstance, instance);
                    m_device = CTunerLogDevice::create(instance, eventClient(this), 0);
                    if (!m_device)
                        hbAssertFailed(1712, fileNameDevCtrl);
                    m_device->getFBlockName()->addListener(*this);
                }
            } else {
                trace.info(msgBlockFound, m_device->getFBlockName()->m_name.getText().c_str(), m_device->instanceId());
                registerFunctions();
                deviceConnected();
            }
        } else {
            trace.error(msgInstanceMissing);
        }
    }
}

void CGAMFMTunerDevCtrl::announcementFocusChanged(const int &source, const int &sink, const int &state)
{
    CHBTrace trace(&traceAudioFocus);
    switch (state) {
    case 0:
        if (isAudioFocusLost()) {
            trace.info(msgFocusLost);
            m_requestFSM.lostAudioFocus();
        }
    case 1:
    case 2:
        if (m_config.getSourceTA() == source) {
            trace.info(msgFocusTA, sink, state);
            m_taFSM.audioStateChanged(state, sink);
            if (m_config.getSourcePTY31() == m_config.getSourceTA())
                m_pty31FSM.audioStateChanged(state, sink);
        } else {
            trace.info(msgFocusPTY31, sink, state);
            m_pty31FSM.audioStateChanged(state, sink);
        }
        break;
    }
}

void CGAMFMTunerDevCtrl::processStatus(const STunerEvent &event)
{
    CHBTrace trace(&traceStatus);
    const STunerEventData &data = event.m_data;
    switch (event.m_data.m_functionId) {
    case 0x200:
        trace.info(msgATWavebandStatus);
        statusWaveband();
        break;
    case 0x205:
        if (event.m_data.m_reason == 4) {
            trace.info(msgATPIError);
            m_exclusiveFSM.deviceATPIError();
        }
        break;
    case 0x201:
        trace.info(msgATStationInfoStatus);
        statusStationInfo();
        break;
    case 0x204:
        trace.info(msgATSeekStatus);
        statusSeek();
        break;
    case 0xf16:
        trace.info(msgATPTYSeekStatus);
        statusPTYSeek();
        break;
    case 0x450:
        trace.info(msgTPSwitchStatus);
        notificationReceived(4, 3);
        m_taFSM.deviceSwitchStatus();
        break;
    case 0xc35:
        trace.info(msgPTY31SwitchStatus);
        notificationReceived(5);
        m_pty31FSM.deviceSwitchStatus();
        break;
    case 0x451:
        trace.info(msgRDSSwitchStatus);
        notificationReceived(13, 1);
        m_switchFSM.deviceRDSSwitch();
        break;
    case 0x452:
        trace.info(msgREGStatus);
        notificationReceived(7, 2);
        m_switchFSM.deviceREG();
        break;
    case 0xf06:
        trace.info(msgStereoStatusStatus);
        notificationReceived(16);
        m_switchFSM.deviceStereoStatus();
        break;
    case 0xc09:
        trace.info(msgTPStatusStatus);
        notificationReceived(3);
        m_informationFSM.deviceTPStatus();
        break;
    case 0xc08:
        trace.info(msgDTTPSelectionStatus);
        notificationReceived(6);
        m_switchFSM.deviceDTTPSelection();
        break;
    case 0x454:
        trace.info(msgAutostoreResult);
        m_exclusiveFSM.deviceAutostoreResult();
        break;
    case 0x455:
        trace.info(msgTAInfoStatus);
        statusTAInfo();
        break;
    case 0x459:
        trace.info(msgPTY31MessageStatus);
        statusPTY31Message();
        break;
    case 0x456:
        trace.info(msgTAMessageStatus);
        statusTAMessage();
        break;
    case 0xc05:
        trace.info(msgATRegionCodeStatus);
        statusRegionCode();
        break;
    case 0xc06:
        trace.info(msgATRegionCodeInfoStatus);
        statusRegionCodeInfo();
        break;
    case 0xccd:
        trace.info(msgATStationsTriggerStatus);
        statusATStationsTrigger();
        break;
    case 0xc10:
        trace.info(msgATStationsStatus);
        statusATStations(event);
        break;
    case 0xc03:
        trace.info(msgATPresetsFreqStatus);
        statusATPresets(event);
        break;
    case 0xccc:
        trace.info(msgDTStationsTriggerStatus);
        statusDTStationsTrigger();
        break;
    case 0xc17:
        trace.info(msgDTStationsFreqStatus);
        statusDTStations(event);
        break;
    case 0xc50:
        trace.info(msgATLastSituationStatus);
        notificationReceived(24, 4);
        break;
    case 0xc51:
        trace.info(msgATHDLastSituationHDStatus);
        notificationReceived(24, 4);
        break;
    case 0x45a:
        trace.info(msgRadiotextStatus);
        statusRadiotext();
        break;
    case 0xcb4:
        trace.info(msgATForceCommonFrequencyDCStatus);
        m_engineeringFSM.deviceForceCommonFrequency();
        break;
    case 0xc21:
        trace.info(msgTestDataStatus);
        m_engineeringFSM.deviceTestData();
        break;
    case 0xc80:
        trace.info(msgAntennaSwitchStatus);
        m_engineeringFSM.deviceAntenna();
        break;
    case 0xcb1:
        trace.info(msgATPowerSupplyAntennaDCResultError);
        sessionFinished(static_cast<unsigned short>(event.m_data.m_functionId));
        break;
    case 0xcb2:
        trace.info(msgATPowerSupplyAntennaDCStatus);
        m_engineeringFSM.deviceAntenna();
        break;
    case 0xc81:
        trace.info(msgDiversityModeStatus);
        profilePartReceived(0);
        m_engineeringFSM.deviceDiversityMode(static_cast<int>(m_config.m_directControl));
        break;
    case 0xcb0:
        if (m_config.isDirectControl()) {
            trace.info(msgATEngModeInfoDCStatus);
            m_engineeringFSM.deviceEngModeInfo();
        } else {
            trace.info(msgDiversityModeStatus);
            m_engineeringFSM.deviceDiversityMode(static_cast<int>(m_config.isDirectControl()));
        }
        break;
    case 0xf01:
        trace.info(msgDiagSwitchStatus);
        break;
    case 0xf02:
        trace.info(msgDiagFieldStrengthStatus);
        m_engineeringFSM.deviceFieldStrength();
        break;
    case 0xf03:
        trace.info(msgDiagFrequencyStatus);
        m_engineeringFSM.deviceTunerFrequency();
        break;
    case 0xf04:
        trace.info(msgDiagAntennaStateStatus);
        m_engineeringFSM.deviceAntennaState();
        break;
    case 0xf0a:
        trace.info(msgDiagAntennaSwitchStatus);
        m_engineeringFSM.deviceDiagAntennaSwitch();
        break;
    case 0xf14:
        trace.info(msgAntennaAvailabilityStatus);
        m_engineeringFSM.deviceAntennaAvailability();
        break;
    case 0xf15:
        trace.info(msgSeekThresholdsStatus);
        m_engineeringFSM.deviceSeekThresholds(static_cast<int>(data.m_parameter));
        break;
    case 0xcb3:
        trace.info(msgATShortTermAntennaDiagnosticsDCResultError);
        m_engineeringFSM.setDiagnosticsRunning(event.m_data.m_reason != 2);
        m_engineeringFSM.deviceAntennaDiagnostics();
        break;
    case 0xfa0:
        trace.info(msgTunerOccupiedStateStatus);
        m_switchFSM.deviceTunerOccupiedState();
        break;
    case 0xf0c:
        trace.info(msgHDStationInfoStatus);
        notificationReceived(18);
        m_informationFSM.deviceHDStationInfo();
        break;
    case 0xf10:
        trace.info(msgHDBlendingStatus);
        m_engineeringFSM.deviceBlendingData();
        break;
    case 0xf0d:
        trace.info(msgHDStatusStatus);
        m_engineeringFSM.deviceHDTestData(testDataHDStatus);
        break;
    case 0xca0:
        trace.info(msgATHDGerneralInfoDCStatus);
        notificationReceived(19);
        m_informationFSM.deviceHDStationInfo();
        break;
    case 0xca1:
        if (m_config.m_directControl) {
            trace.info(msgATHDMetaDataDCStatus);
            notificationReceived(20);
            m_informationFSM.deviceHDStationInfo();
        } else {
            trace.info(msgHDSwitchStatus);
            notificationReceived(17);
            m_switchFSM.deviceHDSwitch();
        }
        break;
    case 0xca2:
        if (m_config.m_directControl) {
            trace.info(msgATHDAudioTypeDCStatus);
            notificationReceived(21);
            m_switchFSM.deviceHDSwitch();
        } else {
            trace.info(msgHDStationSelectResultError);
            m_exclusiveFSM.deviceHDStationSelect();
        }
        break;
    case 0xca3:
        trace.info(msgATHDSelectProgramServiceDCResultAckErrorAck);
        sessionFinished(static_cast<unsigned short>(event.m_data.m_functionId));
        m_exclusiveFSM.deviceHDStationSelect();
        break;
    case 0xca4:
        trace.info(msgATHDCurrentProgramServiceDCStatus);
        notificationReceived(22);
        m_informationFSM.deviceHDStationInfo();
        break;
    case 0xca5:
        trace.info(msgATHDBlendingSettingsDCStatus);
        m_engineeringFSM.deviceBlendingData();
        break;
    case 0xc16:
        trace.info(msgTMCStatusStatus);
        notificationReceived(23);
        m_informationFSM.deviceTMCStatus();
        break;
    case 0xf00:
        trace.info(msgFBlockNameDCStatus);
        statusBlockName();
        break;
    case 0xf09:
        trace.info(msgDiagPMBusCommandStatus);
        m_engineeringFSM.deviceDiagPMBusCommand();
        break;
    case 0xf1d:
        notificationReceived(15);
        m_properties.updateStations();
        break;
    default:
        hbErrorMsg(1200, fileNameDevCtrl, msgUnknownFunction);
        break;
    }
}

void CGAMFMTunerDevCtrl::processEvent(const STunerEvent &event)
{
    CHBTrace trace(&traceEvent);
    switch (event.m_data.m_reason) {
    case 11:
        tunerConnected = 1;
        trace.info(msgConnected, m_device->instanceId());
        hbLog(0, 5, msgTunerConnected, m_device->instanceId());
        if (m_config.m_queryBlockName) {
            trace.info(msgQueryBlockName);
            m_device->getFBlockName()->requestGet();
            m_device->getFBlockName()->send();
        } else {
            deviceConnected();
        }
        break;
    case 12:
        tunerConnected = 0;
        trace.info(msgDisconnected);
        m_requestHandler.clearRequests();
        initializeNotifications();
        if (m_properties.isProfileComplete() == 1) {
            storeLastSettings();
            m_profileState = 1;
        }
        if (m_config.isKeptAfterDisconnect()) {
            m_masterFSM.reset();
            m_masterFSM.start();
        } else {
            m_masterFSM.deviceDisconnected();
        }
        break;
    case 0:
    case 1:
    case 2:
    case 4:
    case 7:
        processStatus(event);
        break;
    case 14: {
        const STunerEventData &data = event.m_data;
        trace.warning(msgInternalError, data.m_functionId, data.m_parameter, data.m_detail);
        break;
    }
    case 6:
        break;
    case 10:
        trace.warning(msgStatusTimeout, event.m_data.m_functionId);
        if (tunerConnected == 1) {
            switch (event.m_data.m_functionId) {
            case 0xc06:
                trace.info(msgGetRegionCodeInfo);
                m_device->getATRegionCodeInfo()->prepare();
                m_device->getATRegionCodeInfo()->requestGet();
                m_device->getATRegionCodeInfo()->send();
                break;
            case 0xc35:
                trace.info(msgGetPTY31Switch);
                m_device->getPTY31Switch()->prepare();
                m_device->getPTY31Switch()->requestGet();
                m_device->getPTY31Switch()->sendDelayed(1);
                break;
            case 0xc50:
                trace.info(msgGetLastSituation);
                m_device->getATLastSituation()->prepare();
                m_device->getATLastSituation()->requestGet();
                m_device->getATLastSituation()->send();
                break;
            }
        }
        break;
    case 8:
        trace.error(msgMethodTimeout, event.m_data.m_functionId);
        sessionFinished(static_cast<unsigned short>(event.m_data.m_functionId));
        break;
    case 9:
        trace.error(msgNotificationTimeout, event.m_data.m_functionId);
        break;
    case 13:
        trace.info(msgInstancesChanged);
        CTunerDeviceManager::getInstance()->getInstances(tunerDeviceType(), &m_instances);
        m_tried.resize(0, 0);
        for (int i = 0; i < m_instances.count(); i++)
            m_tried.append(0);
        break;
    default:
        trace.error(msgUnknownReason, event.m_data.m_reason);
        break;
    }
}

void CGAMFMTunerDevCtrl::wavebandFocusChanged(const int &source, const int &sink, const int &state)
{
    CHBTrace trace(&traceAudioFocus);
    int index = m_focus.find(sink);
    if (index == -1) {
        CTunerFocusStates states;
        for (unsigned i = 0; i < 5; i++)
            states.append(0);
        m_focus.insert(sink, states);
        index = m_focus.find(sink);
    }
    if (index == -1) {
        hbAssertFailed(2209, fileNameDevCtrl);
    } else {
        int waveband = audioSourceToWaveband(source);
        unsigned previous = m_focus.at(index)[waveband];
        m_focus.at(index)[waveband] = state;
        m_exclusiveHandler.setAudibleSink(state == 2 ? sink : -2);
        trace.info(msgFocusWaveband, waveband, sink, previous, state);
        switch (previous) {
        case 0:
            switch (state) {
            case 1:
            case 2:
            case 3:
                requestWaveband(waveband);
                break;
            }
            break;
        case 1:
            switch (state) {
            case 1:
            case 2:
            case 3:
                if (waveband != m_waveband || m_announcementStation.m_frequency)
                    requestWaveband(waveband);
                else if (state == 2)
                    m_exclusiveHandler.setAudible(0);
                break;
            }
            break;
        case 2:
        case 3:
            switch (state) {
            case 2:
            case 3:
                if (waveband != m_waveband || m_announcementStation.m_frequency)
                    requestWaveband(waveband);
                else if (state == 2)
                    m_exclusiveHandler.setAudible(0);
                break;
            }
            break;
        }
        if (!state && isAudioFocusLost()) {
            trace.info(msgFocusLostWaveband);
            m_requestFSM.lostAudioFocus();
        }
    }
}

void CGAMFMTunerDevCtrl::audioFocusChanged(const int &source, const int &sink, const int &state)
{
    CHBTrace trace(&traceAudioFocus);
    if (m_config.getSourceTA() == source || m_config.getSourcePTY31() == source)
        announcementFocusChanged(source, sink, state);
    else if (m_config.getSourceSW() == source || m_config.getSourceLW() == source || m_config.getSourceAM() == source ||
             m_config.getSourceFM() == source || m_config.getSourceWB() == source)
        wavebandFocusChanged(source, sink, state);
}

void CGAMFMTunerDevCtrl::processAudioEvent(const STunerEvent &event)
{
    CHBTrace trace(&traceAudioFocus);
    if (event.m_data.m_parameter == (int)0xc0000005) {
        int state = m_audioManagement->getState();
        const CTunerReadyFlag &ready = m_audioManagement->m_ready;
        if (isAudioAvailable(state, ready))
            m_masterFSM.audioAudioManagementAvailable();
    } else if (m_config.isAudioFocusEnabled()) {
        int request = m_audioManagement->m_states.m_request;
        int response = m_audioManagement->m_states.m_response;
        const int &source = m_audioManagement->m_source;
        const int &sink = m_audioManagement->m_sink;
        if (request == 2) {
            if (response == 2) {
                switch ((unsigned)event.m_data.m_parameter) {
                case 0x80000000:
                    trace.info(msgStartSource);
                    audioFocusChanged(source, sink, 2);
                    break;
                case 0x80000002:
                    trace.info(msgPauseSource);
                    audioFocusChanged(source, sink, 1);
                    break;
                case 0x80000001:
                    trace.info(msgAudibleSource);
                    audioFocusChanged(source, sink, 3);
                    break;
                case 0x80000003:
                case 0x80000004:
                    trace.info(msgStopSource);
                    audioFocusChanged(source, sink, 0);
                    break;
                default:
                    trace.warning(msgUnknownResponse);
                    break;
                }
            }
        }
    }
}

void CGAMFMTunerDevCtrl::processRequests(const STunerEvent &event)
{
    m_requestHandler.processRequests(event.m_data);
}

void STunerSessionList::clear()
{
    resize(0, STunerSession());
}

void CGAMFMTunerDevCtrl::sessionFinished(const unsigned short &functionId)
{
    for (int i = 0; i < m_sessions.count(); i++) {
        if (!functionId || m_sessions[i].isFunction(functionId)) {
            switch (m_sessions[i].m_functionId) {
            case 0xcb1: {
                const unsigned short &session = m_sessions[i].m_session;
                m_device->getATPowerSupplyAntenna()->abort(session);
                break;
            }
            case 0xcb3: {
                const unsigned short &session = m_sessions[i].m_session;
                m_device->getATShortTermAntennaDiagnostics()->abort(session);
                break;
            }
            case 0xca3: {
                const unsigned short &session = m_sessions[i].m_session;
                m_device->getATHDSelectProgramServiceDC()->abort(session);
                break;
            }
            default:
                hbErrorMsg(1973, fileNameDevCtrl, msgUnknownSessionMethod);
                break;
            }
            if (functionId) {
                m_sessions.remove(functionId);
                break;
            }
        }
    }
    if (!functionId)
        m_sessions.clear();
}
