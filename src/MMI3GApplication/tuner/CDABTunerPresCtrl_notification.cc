/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceRegisterAudioSources __asm__("d_09d006ac");
extern const char msgRegisterAudioSources[] __asm__("s_09694c34");

void CDABTunerPresCtrl::enableListNotifications()
{
    if (isRadioUnit() == 1) {
        m_device->getEnsembleList().addListener(this);
        m_device->getAudioServiceList().addListener(this);
        m_device->getEnsembleList().enableNotification();
        m_device->getAudioServiceList().enableNotification();
        startListUpdates();
    }
}

void CDABTunerPresCtrl::switchTestNotifications()
{
    if (m_testMode != TESTMODE_ON) {
        if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
            m_device->getQualityInfo().disableNotification();
            m_device->getForegroundModule().disableNotification();
            m_device->getMOTDecoder().disableNotification();
            m_device->getBackgroundScan().disableNotification();
        }
    } else if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        m_device->getQualityInfo().enableNotification();
        m_device->getForegroundModule().enableNotification();
        m_device->getMOTDecoder().enableNotification();
        m_device->getBackgroundScan().enableNotification();
    }
}

void CDABTunerPresCtrl::switchTestListeners()
{
    if (m_testMode != TESTMODE_ON) {
        if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
            m_device->getQualityInfo().removeListener(this);
            m_device->getForegroundModule().removeListener(this);
            m_device->getMOTDecoder().removeListener(this);
            m_device->getBackgroundScan().removeListener(this);
        }
    } else if (m_deviceType == DAB_DEVICE_RADIO_UNIT) {
        m_device->getQualityInfo().addListener(this);
        m_device->getForegroundModule().addListener(this);
        m_device->getMOTDecoder().addListener(this);
        m_device->getBackgroundScan().addListener(this);
    }
}

void CDABTunerPresCtrl::disableNotifications()
{
    if (isRadioUnit() == 1) {
        m_device->getEnsembleList().disableNotification();
        m_device->getAudioServiceList().disableNotification();
        m_device->getAudioComponentList().disableNotification();
        m_device->getCurrentEnsemble().disableNotification();
        m_device->getTunerStatus().disableNotification();
        m_device->getDRC().disableNotification();
        m_device->getCurrentAudioService().disableNotification();
        m_device->getCurrentAudioComponent().disableNotification();
        m_device->getLinking().disableNotification();
        m_device->getRadioText().disableNotification();
        m_device->getUserAppList().disableNotification();
        if (tunerVariant == 1) {
            m_device->getAnnouncementFilter().disableNotification();
            m_device->getAnnouncementStatus().disableNotification();
        }
        m_device->getTunerOccupiedState().disableNotification();
        m_device->getLinkingDelay().disableNotification();
        m_device->getLinkingTuner().disableNotification();
        if (m_frequencyListActive == 1)
            m_device->getFrequencyList().disableNotification();
        switchTestNotifications();
    }
}

void CDABTunerPresCtrl::enableNotifications()
{
    if (isRadioUnit() == 1) {
        m_device->getCurrentEnsemble().enableNotification();
        m_device->getCurrentAudioService().enableNotification();
        m_device->getCurrentAudioComponent().enableNotification();
        m_device->getTunerStatus().enableNotification();
        m_device->getDRC().enableNotification();
        m_device->getLinking().enableNotification();
        m_device->getRadioText().enableNotification();
        m_device->getUserAppList().enableNotification();
        if (tunerVariant == 1) {
            m_device->getAnnouncementFilter().enableNotification();
            m_device->getAnnouncementStatus().enableNotification();
        }
        m_device->getTunerOccupiedState().enableNotification();
        m_device->getLinkingDelay().enableNotification();
        m_device->getLinkingTuner().enableNotification();
        if (m_frequencyListActive == 1)
            m_device->getFrequencyList().enableNotification();
        switchTestNotifications();
    }
}

void CDABTunerPresCtrl::removeListeners()
{
    if (isRadioUnit() == 1) {
        m_device->getSeekService().removeListener(this);
        m_device->getTuneEnsemble().removeListener(this);
        m_device->getSelectAudioService().removeListener(this);
        m_device->getCurrentAudioService().removeListener(this);
        m_device->getCurrentAudioComponent().removeListener(this);
        m_device->getRadioText().removeListener(this);
        m_device->getUserAppList().removeListener(this);
        m_device->getSelectUserApp().removeListener(this);
        m_device->getLinking().removeListener(this);
        if (tunerVariant == 1) {
            m_device->getAnnouncementFilter().removeListener(this);
            m_device->getAnnouncementStatus().removeListener(this);
        }
        m_device->getTunerOccupiedState().removeListener(this);
        m_device->getDRC().removeListener(this);
        m_device->getLinkingDelay().removeListener(this);
        m_device->getLinkingTuner().removeListener(this);
        if (m_frequencyListActive == 1)
            m_device->getFrequencyList().removeListener(this);
        m_device->getCurrentEnsemble().removeListener(this);
        m_device->getTunerStatus().removeListener(this);
        m_device->getFrequencyTable().removeListener(this);
        m_device->getEnsembleList().removeListener(this);
        m_device->getAudioServiceList().removeListener(this);
        m_device->getAudioComponentList().removeListener(this);
        switchTestListeners();
    }
}

void CDABTunerPresCtrl::addListeners()
{
    if (isRadioUnit() == 1) {
        m_device->getSeekService().addListener(this);
        m_device->getTuneEnsemble().addListener(this);
        m_device->getSelectAudioService().addListener(this);
        m_device->getCurrentAudioService().addListener(this);
        m_device->getCurrentAudioComponent().addListener(this);
        m_device->getRadioText().addListener(this);
        m_device->getUserAppList().addListener(this);
        m_device->getSelectUserApp().addListener(this);
        m_device->getLinking().addListener(this);
        if (tunerVariant == 1) {
            m_device->getAnnouncementFilter().addListener(this);
            m_device->getAnnouncementStatus().addListener(this);
        }
        m_device->getTunerOccupiedState().addListener(this);
        m_device->getDRC().addListener(this);
        m_device->getLinkingDelay().addListener(this);
        m_device->getLinkingTuner().addListener(this);
        if (m_frequencyListActive == 1)
            m_device->getFrequencyList().addListener(this);
        m_device->getCurrentEnsemble().addListener(this);
        m_device->getTunerStatus().addListener(this);
        m_device->getFrequencyTable().addListener(this);
        switchTestListeners();
    }
}

void CDABTunerPresCtrl::registerAudioSources()
{
    CHBTrace trace(&traceRegisterAudioSources);
    int validity = m_audioManagement->getAvailableValidity();
    int available = m_audioManagement->getAvailable();
    if (validity == 2)
        m_audioAvailable = available;
    trace.info(msgRegisterAudioSources, !m_audioAvailable ? notText : emptyText, !m_deviceAvailable ? notText : emptyText);
    if (m_audioAvailable == 1 && m_deviceAvailable == 1) {
        m_audioManagement->registerSource(15, CDABDevice::getFBlockId(), m_device->getInstanceId(), 1);
        m_audioManagement->registerSource(64, CDABDevice::getFBlockId(), m_device->getInstanceId(), 1);
    }
}
