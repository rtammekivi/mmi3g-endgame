/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __sdivsi3_i4=0x08048e3c */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo traceProcessStatusServiceProvider __asm__("d_09d0509c");
extern const CHBTraceInfo traceProcessStatusElectronicCode __asm__("d_09d05090");
extern const CHBTraceInfo traceProcessStatusCategoryList __asm__("d_09d05084");
extern const CHBTraceInfo traceProcessStatusElectronicCodeDataModule __asm__("d_09d05048");
extern const CHBTraceInfo traceProcessStatusBer __asm__("d_09d05024");
extern const CHBTraceInfo traceProcessStatusToneFrequencies __asm__("d_09d05030");
extern const CHBTraceInfo traceProcessStatusSignalQuality __asm__("d_09d05078");
extern const CHBTraceInfo traceProcessStatusStationList __asm__("d_09d0506c");
extern const CHBTraceInfo traceProcessStatusSubscription __asm__("d_09d0503c");
extern const char sProcessStatusServiceProviderXm[] __asm__("s_096e76f0");
extern const char sProcessStatusServiceProviderSirius[] __asm__("s_096e7714");
extern const char sProcessStatusServiceProviderUnknownProvider[] __asm__("s_096e773c");
extern const char sProcessStatusElectronicCodeCode[] __asm__("s_096e776c");
extern const char sProcessStatusCategoryListTimerNotRunningClearAll[] __asm__("s_096e7794");
extern const char sProcessStatusCategoryListPosIsCleared[] __asm__("s_096e77d0");
extern const char sProcessStatusCategoryListPosIsSet[] __asm__("s_096e7800");
extern const char sProcessStatusCategoryListInvalidPosReceived[] __asm__("s_096e782c");
extern const char sProcessStatusElectronicCodeDataModuleCode[] __asm__("s_096e7864");
extern const char sProcessStatusBERErrorBitsTotalBits[] __asm__("s_096e7af8");
extern const char sProcessStatusSignalQualityComposite[] __asm__("s_096e7b54");
extern const char sProcessStatusSignalQualitySatellite[] __asm__("s_096e7b7c");
extern const char sProcessStatusSignalQualityTerrestrial[] __asm__("s_096e7ba4");
extern const char sProcessStatusStationListTimerNotRunningClearAll[] __asm__("s_096e803c");
extern const char sProcessStatusStationListPosIsCleared[] __asm__("s_096e8078");
extern const char sProcessStatusStationListPosIsClearedBecauseSidAnd[] __asm__("s_096e80a8");
extern const char sProcessStatusStationListPosIsSet[] __asm__("s_096e80f8");
extern const char sFormat[] __asm__("s_096e7db0");
extern const char sProcessStatusStationListInvalidPosReceived[] __asm__("s_096e8124");
extern const char sSupscriptionUpdateStable[] __asm__("s_096e818c");
extern const char sStartListNotifications[] __asm__("s_096e81a8");
extern const char sSupscriptionUpdateHasBeenStarted[] __asm__("s_096e81c4");
extern const char sGciUpdateOfModuleFinishedStationsTimer[] __asm__("s_096e81ec");
extern const char sGciUpdateOfModuleFinishedCategoriesTimer[] __asm__("s_096e8248");
extern const char sSubscriptionUpdateIsRunning[] __asm__("s_096e82ac");
extern const char sNot[] __asm__("s_096e82a4");
extern const char sText[] __asm__("s_096e7d34");

void CSDARSTunerPresCtrl::processStatusServiceProvider()
{
    CHBTrace trace(&traceProcessStatusServiceProvider);
    CServiceProviderProperty *property = m_tuner->serviceProvider();
    int provider = 0;
    if (property->m_provider.getValue() == 0) {
        trace.info(sProcessStatusServiceProviderXm);
        provider = 1;
    } else if (property->m_provider.getValue() == 1) {
        trace.info(sProcessStatusServiceProviderSirius);
        provider = 2;
    } else {
        trace.warning(sProcessStatusServiceProviderUnknownProvider);
    }
    setServiceProvider(provider);
}

void CSDARSTunerPresCtrl::processStatusElectronicCode()
{
    CHBTrace trace(&traceProcessStatusElectronicCode);
    const CHBString &code = m_tuner->electronicCode()->m_text.getValue();
    setElectronicCode(code);
    trace.info(sProcessStatusElectronicCodeCode, electronicCode().c_str());
}

void CSDARSTunerPresCtrl::processStatusCategoryList(unsigned pos)
{
    CHBTrace trace(&traceProcessStatusCategoryList);
    if (!m_categoryListTimer.isRunning() && pos == 0) {
        trace.info(sProcessStatusCategoryListTimerNotRunningClearAll);
        m_categoryPositions.clear();
    }
    if (pos <= 254) {
        CListProperty *property = m_tuner->categoryList();
        if ((unsigned char)property->getNumber(property->m_columns[0], pos) == 255) {
            trace.info(sProcessStatusCategoryListPosIsCleared, pos);
            m_categoryPositions.reset(pos);
        } else {
            trace.info(sProcessStatusCategoryListPosIsSet, pos);
            m_categoryPositions.set(pos);
        }
    } else {
        trace.warning(sProcessStatusCategoryListInvalidPosReceived, pos);
    }
    m_categoryListTimer.start(30000, 1);
}

void CSDARSTunerPresCtrl::processStatusElectronicCodeDataModule()
{
    CHBTrace trace(&traceProcessStatusElectronicCodeDataModule);
    const CHBString &code = m_tuner->electronicCodeDataModule()->m_text.getValue();
    setElectronicCodeDataModule(code);
    trace.info(sProcessStatusElectronicCodeDataModuleCode, electronicCodeDataModule().c_str());
}

void CSDARSTunerPresCtrl::processStatusBer()
{
    CHBTrace trace(&traceProcessStatusBer);
    bitErrorRate().m_errorBits = m_tuner->bitErrorRate()->m_errorBits.getUInt();
    bitErrorRate().m_totalBits = m_tuner->bitErrorRate()->m_totalBits.getUInt();
    trace.info(sProcessStatusBERErrorBitsTotalBits, bitErrorRate().m_errorBits, bitErrorRate().m_totalBits);
    CSPHSDARSTunerEngineeringStub::notify(0xc0000002);
}

void CSDARSTunerPresCtrl::processStatusToneFrequencies()
{
    CHBTrace trace(&traceProcessStatusToneFrequencies);
    frequencies().m_right = m_tuner->toneFrequencies()->m_right.getUShort();
    leftFrequency() = m_tuner->toneFrequencies()->m_left.getUShort();
    CSPHSDARSTunerEngineeringStub::notify(0xc0000001);
}

void CSDARSTunerPresCtrl::processStatusSignalQuality()
{
    int composite = 0;
    int satellite = 0;
    int terrestrial = 0;
    CHBTrace trace(&traceProcessStatusSignalQuality);
    CSignalQualityProperty *property = m_tuner->signalQuality();
    switch (property->m_composite.getValue()) {
    case 0:
        composite = 0;
        break;
    case 1:
        composite = 1;
        break;
    case 2:
        composite = 2;
        break;
    case 3:
        composite = 3;
        break;
    case 4:
        composite = 4;
        break;
    }
    switch (property->m_satellite.getValue()) {
    case 0:
        satellite = 0;
        break;
    case 1:
        satellite = 1;
        break;
    case 2:
        satellite = 2;
        break;
    case 3:
        satellite = 3;
        break;
    case 4:
        satellite = 4;
        break;
    }
    switch (property->m_terrestrial.getValue()) {
    case 0:
        terrestrial = 0;
        break;
    case 1:
        terrestrial = 1;
        break;
    case 2:
        terrestrial = 2;
        break;
    case 3:
        terrestrial = 3;
        break;
    case 4:
        terrestrial = 4;
        break;
    }
    printSignalQuality(sProcessStatusSignalQualityComposite, composite);
    printSignalQuality(sProcessStatusSignalQualitySatellite, satellite);
    printSignalQuality(sProcessStatusSignalQualityTerrestrial, terrestrial);
    signalQuality().set(composite, satellite, terrestrial);
    CSPHSDARSTunerStub::notify(SDARS_NOTIFY_SIGNAL_QUALITY);
}

void CSDARSTunerPresCtrl::processStatusStationList(unsigned pos)
{
    CHBTrace trace(&traceProcessStatusStationList);
    if (!m_stationListTimer.isRunning() && pos == 0) {
        trace.info(sProcessStatusStationListTimerNotRunningClearAll);
        m_stationPositions.clear();
    }
    if (pos <= 254) {
        CListProperty *property = m_tuner->stationList();
        if ((unsigned char)property->getNumber(property->m_columns[0], pos) == 255) {
            trace.info(sProcessStatusStationListPosIsCleared, pos);
            m_stationPositions.reset(pos);
        } else {
            unsigned char channel = property->getNumber(property->m_columns[0], pos);
            unsigned char sid;
            if (channel == 199 && (sid = property->getNumber(property->m_columns[1], pos)) == 255) {
                trace.info(sProcessStatusStationListPosIsClearedBecauseSidAnd, pos, sid,
                           channel);
                m_stationPositions.reset(pos);
            } else {
                trace.info(sProcessStatusStationListPosIsSet, pos);
                m_stationPositions.set(pos);
                if (m_updateCount >= 0) {
                    if (m_updateCount < m_updateTotal)
                        ++m_updateCount;
                    CSDARSStatus &status = this->status();
                    unsigned char percentage = m_updateCount * 100 / (m_updateTotal * 2) + 50;
                    if (percentage != status.percentage()) {
                        status.m_percentage = percentage;
                        trace.info(sFormat, subscriptionStatusText(status));
                        CSPHSDARSTunerStub::notify(SDARS_NOTIFY_SUBSCRIPTION);
                    }
                }
                m_stationListTimer.start(30000, 1);
            }
        }
    } else {
        trace.warning(sProcessStatusStationListInvalidPosReceived, pos);
    }
}

void CSDARSTunerPresCtrl::processStatusSubscription()
{
    CHBTrace trace(&traceProcessStatusSubscription);
    CStatusProperty *property = m_tuner->subscriptionStatus();
    CSDARSStatus &status = this->status();
    switch (property->m_antenna.getValue()) {
    case 2:
        if (status.m_audio != 1) {
            m_radioTextTimer.stop();
            radioText().clear();
            CSPHSDARSTunerStub::notify(SDARS_NOTIFY_RADIO_TEXT);
            status.m_audio = 1;
            clearRadioTexts();
        }
        break;
    case 1:
        if (status.m_audio != 2) {
            m_radioTextTimer.start(5000, 1);
            status.m_audio = 2;
        }
        break;
    default:
        status.m_audio = 0;
        break;
    }
    switch (property->m_audio.getValue()) {
    case 1:
        status.m_antenna = 2;
        break;
    case 2:
        status.m_antenna = 1;
        break;
    default:
        status.m_antenna = 0;
        break;
    }
    unsigned char updateId = property->m_updateId.getValue();
    if (updateId == 0) {
        status.m_updateRunning = 2;
        trace.info(sSupscriptionUpdateStable);
    } else if (status.m_updateRunning != 1 && m_updateId != updateId) {
        status.m_updateRunning = 1;
        if (m_notificationTimer.isRunning() == 1) {
            trace.info(sStartListNotifications);
            m_notificationTimer.stop();
            startListNotifications();
        }
        trace.info(sSupscriptionUpdateHasBeenStarted);
        clearRadioTexts();
    }
    m_updateId = updateId;
    int channelMap = status.m_channelMap;
    switch (property->m_channelMap.getValue()) {
    case 1:
        status.m_channelMap = 2;
        break;
    case 2:
        status.m_channelMap = 1;
        break;
    default:
        status.m_channelMap = 0;
        break;
    }
    if (status.m_updateRunning != 1) {
        if (status.m_channelMap == 1) {
            unsigned char percentage = property->m_percentage.getValue();
            status.m_percentage = percentage / 2;
            if (channelMap == 2)
                clearRadioTexts();
        } else if (channelMap == 1 && status.m_channelMap == 2) {
            status.m_channelMap = channelMap;
            if (m_updateCount < 0) {
                status.m_percentage = 50;
                m_updateCount = 0;
                if (stationList().count() > 0)
                    m_updateTotal = stationList().count();
                if (m_notificationTimer.isRunning() == 1) {
                    trace.info(sStartListNotifications);
                    m_notificationTimer.stop();
                    startListNotifications();
                }
                if (!m_stationListTimer.isRunning()) {
                    trace.info(sGciUpdateOfModuleFinishedStationsTimer);
                    m_stationPositions.clear();
                    m_stationListTimer.start(30000, 1);
                }
                if (!m_categoryListTimer.isRunning()) {
                    trace.info(sGciUpdateOfModuleFinishedCategoriesTimer);
                    m_categoryPositions.clear();
                    m_categoryListTimer.start(30000, 1);
                }
            }
        }
    } else {
        status.m_channelMap = 2;
        status.m_percentage = 0;
        m_updateCount = -1;
        m_updateTimer.stop();
    }
    switch (property->m_subscription.getValue()) {
    case 1:
        status.m_subscription = 2;
        break;
    case 2:
        status.m_subscription = 1;
        break;
    default:
        status.m_subscription = 0;
        break;
    }
    switch (property->m_dataUpdate.getValue()) {
    case 1:
        status.m_dataUpdate = 2;
        break;
    case 2:
        status.m_dataUpdate = 1;
        break;
    default:
        status.m_dataUpdate = 0;
        break;
    }
    switch (property->m_dataSubscription.getValue()) {
    case 1:
        status.m_dataSubscription = 2;
        break;
    case 2:
        status.m_dataSubscription = 1;
        break;
    default:
        status.m_dataSubscription = 0;
        break;
    }
    trace.info(sFormat, audioStatusText(status));
    trace.info(sFormat, subscriptionStatusText(status));
    trace.info(sFormat, dataStatusText(status));
    trace.info(sSubscriptionUpdateIsRunning, status.m_updateRunning != 1 ? sNot : sText);
    CSPHSDARSTunerStub::notify(SDARS_NOTIFY_SUBSCRIPTION);
}
