/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CDABFrequencyC1EiRK9CHBString=0x0907672c _ZN9CHBStringD1Ev=0x08077774 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceAnnouncementFilter __asm__("d_09d00790");
extern const char msgAnnouncementFilter[] __asm__("s_096949c0");
extern const CHBTraceInfo traceForegroundModule __asm__("d_09d0073c");
extern const char msgForegroundModule[] __asm__("s_09694a00");
extern const char textOne[] __asm__("s_096949f0");
extern const char textTwo[] __asm__("s_096949f4");
extern const char textUnknown[] __asm__("s_096949f8");
extern const CHBTraceInfo traceLinking __asm__("d_09d00724");
extern const char msgLinking[] __asm__("s_09694a64");
extern const char textOff[] __asm__("s_09694a44");
extern const char textDabOnly[] __asm__("s_09694a48");
extern const char textOn[] __asm__("s_09694a54");
extern const char textUndefined[] __asm__("s_09694a58");
extern const CHBTraceInfo traceOccupiedState __asm__("d_09d0070c");
extern const char msgOccupiedState[] __asm__("s_09694a88");
extern const CHBTraceInfo traceTunerStatusFreq __asm__("d_09d0079c");
extern const char msgTunerStatusFreq[] __asm__("s_09694ab4");
extern const CHBTraceInfo traceAnnouncementStatus __asm__("d_09d00784");
extern const char msgAnnouncementStatus[] __asm__("s_09694acc");
extern const CHBTraceInfo traceRadioText __asm__("d_09d00688");
extern const char msgRadioText[] __asm__("s_09694afc");
extern const char msgQuality[] __asm__("s_09694c80");
extern const char textDab[] __asm__("s_09694c78");
extern const char textFm[] __asm__("s_09694c7c");
extern const CHBTraceInfo traceFollowingMasterState __asm__("d_09d00700");
extern const char msgFollowingMasterState[] __asm__("s_09694c90");
extern const char textNo[] __asm__("s_09694c88");
extern const char textYes[] __asm__("s_09694c8c");
extern const char msgFollowingMasterOff[] __asm__("s_09694cac");
extern const char msgFollowingMasterOn[] __asm__("s_09694cd4");
extern const CHBTraceInfo traceTunerStatusSync __asm__("d_09d007a8");
extern const char msgDelayNotNecessary[] __asm__("s_09694dc4");
extern const char msgDelayStopped[] __asm__("s_09694e04");
extern const char msgTunerStatusSync[] __asm__("s_09694e74");
extern const char textNoSync[] __asm__("s_09694e68");
extern const char textDe[] __asm__("s_09694e6c");
extern const char textIn[] __asm__("s_09694e70");

extern int qualityCleared __asm__("d_09a50278");
extern const CHBString emptyString __asm__("d_09a6b4c0");

static inline int both(int a, int b)
{
    return a & b;
}

void CDABTunerPresCtrl::processProcessing(const CHBNotificationEvent &event)
{
    switch (event.m_functionId) {
    case 0x221:
        processProcessingSeekService();
        break;
    case 0x222:
        processProcessingTuneEnsemble();
        break;
    case 0xf02:
        processProcessingSelectAudioService();
        break;
    case 0xf15:
        processProcessingSelectUserAppRU();
        break;
    }
}

void CDABTunerPresCtrl::processStatusAnnouncementFilterRU()
{
    CHBTrace trace(&traceAnnouncementFilter);
    if (trace.isEnabled(64))
        trace.debug(msgAnnouncementFilter, (unsigned short)m_device->getAnnouncementFilter().m_filter.get());
    unsigned short filter = m_device->getAnnouncementFilter().m_filter.get();
    CSPHDABTunerEngineeringStub::updateAnnouncementFilter(filter);
}

void CDABTunerPresCtrl::processStatusEngineeringForegroundModuleRU()
{
    CHBTrace trace(&traceForegroundModule);
    if (trace.isEnabled(64))
        trace.debug(msgForegroundModule,
                    m_device->getForegroundModule().m_module.get() == 1   ? textOne
                    : m_device->getForegroundModule().m_module.get() == 2 ? textTwo
                                                                          : textUnknown);
    int module = m_device->getForegroundModule().m_module.get() == 1 ? 1 : 2;
    updateForegroundModule(module);
}

void CDABTunerPresCtrl::processStatusLinkingRU()
{
    CHBTrace trace(&traceLinking);
    int mode = LINKINGMODE_UNDEFINED;
    if (m_device->getLinking().m_mode.get() == 1) {
        if (!m_followingMaster->getControl().m_active.get())
            mode = LINKINGMODE_OFF;
        else
            mode = LINKINGMODE_ON;
    } else if (m_device->getLinking().m_mode.get() == 2) {
        if (!m_followingMaster->getControl().m_active.get())
            mode = LINKINGMODE_DAB_ONLY;
        else
            mode = LINKINGMODE_ON;
    }
    trace.info(msgLinking, mode == LINKINGMODE_OFF        ? textOff
                                      : mode == LINKINGMODE_DAB_ONLY ? textDabOnly
                                      : mode == LINKINGMODE_ON       ? textOn
                                                                     : textUndefined);
    updateLinkingSwitchStatus(mode);
}

void CDABTunerPresCtrl::processStatusTunerOccupiedStateRU()
{
    CHBTrace trace(&traceOccupiedState);
    int status = 0;
    unsigned short state = m_device->getTunerOccupiedState().m_state.get();
    if ((state & 1) > 0)
        status |= 2;
    if ((state & 2) > 0)
        status |= 8;
    if ((state & 4) > 0)
        status |= 4;
    if ((state & 8) > 0)
        status |= 32;
    trace.info(msgOccupiedState, state, status);
    updateLinkingUsageStatus(status);
}

void CDABTunerPresCtrl::processStatusFollowingMasterControl()
{
    processStatusLinkingRU();
    switch (m_followingMaster->getControl().m_source.get()) {
    case 1:
        updateEnforcedLinkingSource(1);
        break;
    case 3:
        updateEnforcedLinkingSource(3);
        break;
    case 2:
        updateEnforcedLinkingSource(2);
        break;
    default:
        updateEnforcedLinkingSource(0);
        break;
    }
}

void CDABTunerPresCtrl::processStatusCurrentAudioComponent(int tag)
{
    m_componentTag = tag;
    int secondary = isMethodRunning();
    if (!secondary) {
        CDABCurrentAudioComponent &attribute = m_device->getCurrentAudioComponent();
        int ensembleId = attribute.getEnsembleId(1);
        int sid = attribute.getSid(1);
        if (attribute.isValidTag(tag) == 1 && both(ensembleId != 0, sid != 0)) {
            CSPHDABTunerStub::getSelectedComponent().set(attribute.getEnsembleId(1), attribute.getEcc(1), attribute.getSid(1),
                                                         attribute.getScidi(1), secondary, emptyString, attribute.isPrimary(1) ^ 1);
            if (attribute.hasLabel(1) == 1)
                CSPHDABTunerStub::getSelectedComponent().setLabel(attribute.getLabel(1), attribute.getLabelMask(1));
        } else {
            CSPHDABTunerStub::getSelectedComponent().clear();
        }
        CSPHDABTunerStub::notify(0xc0000002);
    }
}

void CDABTunerPresCtrl::processStatusCurrentTunerStatusFreq()
{
    CHBTrace trace(&traceTunerStatusFreq);
    CDABCurrentTunerStatus &attribute = m_device->getTunerStatus();
    const CHBString &label = attribute.getLabel(1);
    int frequency = attribute.getFrequency(1);
    updateSelectedFrequency(CDABFrequency(frequency, label));
    if (trace.isEnabled(64))
        trace.debug(msgTunerStatusFreq, label.c_str(), frequency);
}

void CDABTunerPresCtrl::processStatusAnnouncementStatusRU()
{
    CHBTrace trace(&traceAnnouncementStatus);
    int status = 1;
    if (m_device->getAnnouncementStatus().isActive(1) == 1) {
        unsigned short type = m_device->getAnnouncementStatus().getType(1);
        if (type) {
            unsigned short mask = 1;
            for (int i = 1; i <= 16; i++) {
                if ((type & mask) > 0) {
                    status = i + 1;
                    break;
                }
                mask *= 2;
            }
        }
    }
    trace.info(msgAnnouncementStatus, status);
    CSPHDABTunerEngineeringStub::updateAnnouncementStatus((DABAnnouncementStatus)status);
}

void CDABTunerPresCtrl::updateRadioText(const CHBString &text)
{
    CHBTrace trace(&traceRadioText);
    CDABRadioText &radioText = CSPHDABTunerStub::getRadioText();
    if (trace.isEnabled(64))
        trace.debug(msgRadioText, m_ensembleId, m_sid, m_scidi, text.c_str());
    radioText.setEnsembleId(m_ensembleId);
    radioText.setEcc(m_ecc);
    radioText.setSid(m_sid);
    radioText.setScidi(m_scidi);
    radioText.setText(text);
    CSPHDABTunerStub::notify(0xc0000009);
}

void CDABTunerPresCtrl::processStatusLinkingTuner()
{
    CDABLinkingTunerInfo &info = CSPHDABTunerEngineeringStub::getLinkingTunerInfo();
    CDABLinkingTuner &attribute = m_device->getLinkingTuner();
    info.m_0 = attribute.m_0.get();
    info.m_1 = attribute.m_1.get();
    info.m_2 = attribute.m_2.get();
    info.m_3 = attribute.m_3.get();
    info.m_4 = attribute.m_4.get();
    info.m_5 = attribute.m_5.get();
    info.m_6 = attribute.m_6.get();
    CSPHDABTunerEngineeringStub::notify(0xc000000a);
}

void CDABTunerPresCtrl::processStatusLinkingDelay()
{
    CDABLinkingDelayInfo &info = CSPHDABTunerEngineeringStub::getLinkingDelayInfo();
    CDABLinkingDelay &attribute = m_device->getLinkingDelay();
    info.m_0 = attribute.m_0.get();
    info.m_1 = attribute.m_1.get();
    info.m_2 = attribute.m_2.get();
    info.m_3 = attribute.m_3.get();
    info.m_4 = attribute.m_4.get();
    info.m_6 = attribute.m_5.get();
    info.m_8 = attribute.m_6.get();
    info.m_10 = attribute.m_7.get();
    CSPHDABTunerEngineeringStub::notify(0xc0000011);
}

void CDABTunerPresCtrl::processStatusFollowingMasterSettings()
{
    CDABFollowingMasterSettings &settings = CSPHDABTunerEngineeringStub::getFollowingMasterSettings();
    switch ((unsigned short)m_followingMaster->getSettings().m_enforcedSource.get()) {
    case 0:
        settings.setEnforcedSource(1);
        break;
    case 0x4301:
        settings.setEnforcedSource(2);
        break;
    case 0x4001:
        settings.setEnforcedSource(3);
        break;
    default:
        settings.setEnforcedSource(0);
        break;
    }
    settings.setQualityLinkingThreshold(m_followingMaster->getSettings().m_qualityLinkingThreshold.get());
    settings.setLinkBackDelay(m_followingMaster->getSettings().m_linkBackDelay.get());
    settings.setFMMinQualityThreshold(m_followingMaster->getSettings().m_fmMinQualityThreshold.get());
    settings.set7(m_followingMaster->getSettings().m_7.get());
    settings.print();
    CSPHDABTunerEngineeringStub::notify(0xc0000005);
}

void CDABTunerPresCtrl::updateQualityText()
{
    if (m_1704 == 1) {
            CSPHDABTunerStub::getQualityInfo().format(msgQuality, m_quality, !m_fmActive ? textDab : textFm);
        CSPHDABTunerStub::notify(0xc0000012);
        qualityCleared = 0;
    } else if (!qualityCleared) {
            updateQualityInfo(emptyString);
        qualityCleared = 1;
    }
}

void CDABTunerPresCtrl::processStatusFollowingMasterState()
{
    CHBTrace trace(&traceFollowingMasterState);
    if (trace.isEnabled(64))
        trace.debug(msgFollowingMasterState, !m_followingMaster->getState().m_fm.get() ? textNo : textYes,
                    !isMethodRunning() ? textNo : textYes);
    if (!m_followingMaster->getState().m_fm.get() || isMethodRunning() == 1) {
        trace.info(msgFollowingMasterOff);
        updateLinkingStatus(1);
        m_fmActive = 0;
    } else {
        trace.info(msgFollowingMasterOn);
        updateLinkingStatus(2);
        m_fmActive = 1;
    }
    updateQualityText();
}

void CDABTunerPresCtrl::processStatusCurrentTunerStatusSync()
{
    CHBTrace trace(&traceTunerStatusSync);
    CDABCurrentTunerStatus &attribute = m_device->getTunerStatus();
    int mute = attribute.getMute(1);
    int valid = attribute.getServiceValid(1);
    m_sync = attribute.getSync(1);
    CSPHDABTunerEngineeringStub::updateSync(m_sync);
    CSPHDABTunerEngineeringStub::updateMute(mute);
    CSPHDABTunerEngineeringStub::updateServiceValid(valid);
    if (!m_sync) {
        CSPHDABTunerStub::updateSyncStatus(1);
    } else if (mute == 1) {
        CSPHDABTunerStub::updateSyncStatus(2);
    } else if (!valid) {
        CSPHDABTunerStub::updateSyncStatus(3);
    } else {
        CSPHDABTunerStub::updateSyncStatus(4);
        if (m_delayResponse == 1) {
            m_delayResponse = 0;
            trace.info(msgDelayNotNecessary);
        }
        if (m_delayResponseTimer.isRunning() == 1) {
            trace.info(msgDelayStopped);
            m_delayResponseTimer.stop();
            responseSelectService(3);
            triggerNextMethodAfterAbort();
        }
    }
    trace.info(msgTunerStatusSync, !m_sync ? textNoSync : emptyText, !mute ? textDe : emptyText,
               !valid ? textIn : emptyText);
}
