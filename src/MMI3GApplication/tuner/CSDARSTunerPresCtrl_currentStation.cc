/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo traceProcessStatusCurrentStationInfo __asm__("d_09d05060");
extern const char sProcessStatusCurrentStationInfoNewChannelSelectedDeleteStoredRadio[] __asm__("s_096e86f0");
extern const char sProcessStatusCurrentStationInfoReceivedStationInvalidChannelSidReceived[] __asm__("s_096e8744");
extern const char sTunePreviouslySelectedStationAgain[] __asm__("s_096e87a0");
extern const char sTuneProcessAlreadyRunning[] __asm__("s_096e87cc");

void CSDARSTunerPresCtrl::processStatusCurrentStationInfo()
{
    CHBTrace trace(&traceProcessStatusCurrentStationInfo);
    CCurrentStationProperty *property = m_tuner->currentStationInfo();
    unsigned char number = property->m_number.getValue();
    unsigned char sid = property->m_sid.getValue();
    if (isStationValid(number, sid) == 1) {
        CSDARSStation &station = currentStation();
        const CHBString &shortName = property->m_shortName.getValue();
        const CHBString &longName = property->m_longName.getValue();
        int subscribed = property->m_subscription.getValue() == 1   ? 2
                         : property->m_subscription.getValue() == 2 ? 1
                                                                    : 0;
        unsigned char category = property->m_category.getValue();
        station.set(number, sid, shortName, longName, subscribed, category);
        CSDARSStation &current = currentStation();
        if (current.m_longName.isEmpty())
            current.m_longName = current.m_shortName;
        if (m_storedRadioText.m_station != current.m_number) {
            trace.info(sProcessStatusCurrentStationInfoNewChannelSelectedDeleteStoredRadio);
            m_storedRadioText.clear();
            m_radioTextTimer.stop();
        }
        printStation(0, current);
        CSPHSDARSTunerStub::notify(SDARS_NOTIFY_CURRENT_STATION);
    } else {
        trace.warning(sProcessStatusCurrentStationInfoReceivedStationInvalidChannelSidReceived, number, sid);
        if (!m_selectStationTimer.isRunning()) {
            trace.info(sTunePreviouslySelectedStationAgain);
            retuneSelectedStation();
        } else {
            trace.info(sTuneProcessAlreadyRunning);
        }
    }
}

void CSDARSTunerPresCtrl::processStatus(const CFBlockInfoEvent &event)
{
    const CFBlockInfo &info = event.m_info;
    switch (event.m_info.m_functionId) {
    case 533:
        processStatusServiceProvider();
        break;
    case 534:
        processStatusElectronicCode();
        break;
    case 1044:
        processStatusCategoryList(info.m_pos);
        break;
    case 3842:
        processStatusSignalQuality();
        break;
    case 3857:
        processStatusStationList(info.m_pos);
        break;
    case 3858:
        processStatusCurrentStationInfo();
        break;
    case 3861:
        processStatusRadioText();
        break;
    case 3872:
        processStatusElectronicCodeDataModule();
        break;
    case 3921:
        processStatusSubscription();
        break;
    case 4001:
        processStatusToneFrequencies();
        break;
    case 4002:
        processStatusBer();
        break;
    }
}
