/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c snprintf=0x080492f0 */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo tracePrintOperatingMode __asm__("d_09d04f58");
extern const CHBTraceInfo tracePrintRequestStatus __asm__("d_09d04f40");
extern const CHBTraceInfo tracePrintSelection __asm__("d_09d04f28");
extern const CHBTraceInfo tracePrintSignalQuality __asm__("d_09d04f34");
extern const CHBTraceInfo tracePrintStation __asm__("d_09d04f94");
extern const CHBTraceInfo tracePrintCategory __asm__("d_09d04f88");
extern const CHBTraceInfo tracePrintRadioTexts __asm__("d_09d04f70");
extern const CHBTraceInfo tracePrintVersions __asm__("d_09d04f4c");
extern const char sBroadcast[] __asm__("s_096e7654");
extern const char sTone[] __asm__("s_096e7660");
extern const char sBer[] __asm__("s_096e7668");
extern const char sDiag[] __asm__("s_096e766c");
extern const char sWaitForProcessing[] __asm__("s_096e7898");
extern const char sWaitForAbort[] __asm__("s_096e78ac");
extern const char sWaitForDone[] __asm__("s_096e78bc");
extern const char sNoSignal[] __asm__("s_096e7b2c");
extern const char sWeak[] __asm__("s_096e7b38");
extern const char sGood[] __asm__("s_096e7b40");
extern const char sExcellent[] __asm__("s_096e7b48");
extern const char sSelectStationRunning[] __asm__("s_096e7ea0");
extern const char sSelectionAborted[] __asm__("s_096e7eb8");
extern const char sSelectionDone[] __asm__("s_096e7ecc");
extern const char sStationInvalid[] __asm__("s_096e7edc");
extern const char sStationNotSubscribed[] __asm__("s_096e7eec");
extern const char sGciUpdateRunning[] __asm__("s_096e7f04");
extern const char sYes[] __asm__("s_096e7fc4");
extern const char sNo[] __asm__("s_096e7fc8");
extern const char sStable[] __asm__("s_096e7fcc");
extern const char sUpdating[] __asm__("s_096e7fd4");
extern const char sText[] __asm__("s_096e7d34");
extern const char sNot[] __asm__("s_096e8158");
extern const char sPrintOperatingMode[] __asm__("s_096e7674");
extern const char sPrintOperatingModeRightFreqLeftFreq[] __asm__("s_096e768c");
extern const char sFormat[] __asm__("s_096e78cc");
extern const char sModeStation[] __asm__("s_096e7adc");
extern const char sNext[] __asm__("s_096e7ab4");
extern const char sPrevious[] __asm__("s_096e7abc");
extern const char sNumber[] __asm__("s_096e7ac8");
extern const char sSid[] __asm__("s_096e7ad0");
extern const char sAbort[] __asm__("s_096e7ad4");
extern const char sStation[] __asm__("s_096e7bd0");
extern const char sCategory[] __asm__("s_096e7d7c");
extern const char sFormat2[] __asm__("s_096e7db0");
extern const char sDataSubscriptionDataUpdate[] __asm__("s_096e7fe0");
extern const char sSubscriptionChannelMapPercentage[] __asm__("s_096e8008");
extern const char sAudioAvailableAntennaConnected[] __asm__("s_096e8160");
extern const char sSystemGenIDVersionMajorRevMinorRevDescription[] __asm__("s_096e839c");

extern "C" int snprintf(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_080492f0");

extern char statusText[] __asm__("d_09d05180");

static inline const char *operatingModeName(int mode)
{
    if (mode == 1)
        return sBroadcast;
    if (mode == 2)
        return sTone;
    if (mode == 3)
        return sBer;
    if (mode == 4)
        return sDiag;
    return undefinedName;
}

static inline const char *requestStatusName(int status)
{
    if (status == 1)
        return sWaitForProcessing;
    if (status == 2)
        return sWaitForAbort;
    if (status == 3)
        return sWaitForDone;
    return undefinedName;
}

static inline const char *signalQualityName(int quality)
{
    if (quality == 1)
        return sNoSignal;
    if (quality == 2)
        return sWeak;
    if (quality == 3)
        return sGood;
    if (quality == 4)
        return sExcellent;
    return undefinedName;
}

static inline const char *selectionName(int state)
{
    if (state == 0)
        return undefinedName;
    if (state == 1)
        return sSelectStationRunning;
    if (state == 2)
        return sSelectionAborted;
    if (state == 3)
        return sSelectionDone;
    if (state == 4)
        return sStationInvalid;
    if (state == 5)
        return sStationNotSubscribed;
    if (state == 6)
        return sGciUpdateRunning;
    return unknownName;
}

static inline const char *yesNoName(int value)
{
    if (value == 2)
        return sYes;
    if (value == 1)
        return sNo;
    return undefinedName;
}

static inline const char *updateName(int value)
{
    if (value == 2)
        return sStable;
    if (value == 1)
        return sUpdating;
    return undefinedName;
}

static inline const char *unstableName(int value)
{
    if (value == 1)
        return sUpdating;
    return undefinedName;
}

static inline const char *channelMapName(int value)
{
    if (value == 2)
        return sStable;
    return unstableName(value);
}

static inline const char *negationName(int value)
{
    if (value == 2)
        return sText;
    if (value == 1)
        return sNot;
    return undefinedName;
}

void CSDARSTunerPresCtrl::clearRadioTexts()
{
    for (int i = 0; i < 256; ++i)
        m_radioTexts[i].setStation(255);
}

void CSDARSTunerPresCtrl::printOperatingMode()
{
    CHBTrace trace(&tracePrintOperatingMode);
    const int &mode = m_operatingMode;
    trace.info(sPrintOperatingMode, operatingModeName(mode));
    if (mode == 2) {
        CSDARSFrequencies &frequencies = this->frequencies();
        if (trace.isEnabled(64))
            trace.debug(sPrintOperatingModeRightFreqLeftFreq, frequencies.m_right, leftFrequency());
    }
}

void CSDARSTunerPresCtrl::printRequestStatus(const char *text, int status)
{
    CHBTrace trace(&tracePrintRequestStatus);
    trace.info(sFormat, text, requestStatusName(status));
}

void CSDARSTunerPresCtrl::printSelection(const char *text, int mode, unsigned char station)
{
    CHBTrace trace(&tracePrintSelection);
    trace.info(sModeStation, text,
               mode == 1   ? sNext
               : mode == 2 ? sPrevious
               : mode == 3 ? sNumber
               : mode == 4 ? sSid
               : mode == 5 ? sAbort
                           : unknownName,
               station);
}

bool CSDARSSelection::operator==(const CSDARSSelection &other) const
{
    return m_mode == other.m_mode && m_station == other.m_station;
}

void CSDARSSelection::operator=(const CSDARSSelection &other)
{
    m_mode = other.m_mode;
    m_station = other.m_station;
}

void CSDARSTunerPresCtrl::printSignalQuality(const char *text, int quality)
{
    CHBTrace trace(&tracePrintSignalQuality);
    trace.info(sFormat, text, signalQualityName(quality));
}

void CSDARSTunerPresCtrl::printStation(int index, const CSDARSStation &station)
{
    CHBTrace trace(&tracePrintStation);
    if (trace.isEnabled(64))
        trace.debug(sStation, index, station.number(), station.sid(),
                    station.shortName(), station.longName(), station.category());
}

void CSDARSTunerPresCtrl::printCategory(int index, const CSDARSCategory &category)
{
    CHBTrace trace(&tracePrintCategory);
    if (trace.isEnabled(64))
        trace.debug(sCategory, index, category.m_id, category.m_shortName.c_str(),
                    category.m_longName.c_str());
}

void CSDARSTunerPresCtrl::printRadioTexts()
{
    CHBTrace trace(&tracePrintRadioTexts);
    for (int i = 0; i < 256; ++i) {
        if (m_radioTexts[i].m_station != 255)
            printRadioText(i, m_radioTexts[i]);
    }
}

const char *CSDARSTunerPresCtrl::selectionStateName(int state)
{
    snprintf(statusText, 100, sFormat2, selectionName(state));
    return statusText;
}

const char *CSDARSTunerPresCtrl::dataStatusText(const CSDARSStatus &status)
{
    snprintf(statusText, 100, sDataSubscriptionDataUpdate, yesNoName(status.m_dataSubscription),
             updateName(status.m_dataUpdate));
    return statusText;
}

const char *CSDARSTunerPresCtrl::subscriptionStatusText(const CSDARSStatus &status)
{
    snprintf(statusText, 100, sSubscriptionChannelMapPercentage, yesNoName(status.m_subscription),
             channelMapName(status.m_channelMap), status.percentage());
    return statusText;
}

const char *CSDARSTunerPresCtrl::audioStatusText(const CSDARSStatus &status)
{
    snprintf(statusText, 100, sAudioAvailableAntennaConnected, negationName(status.m_audio),
             negationName(status.m_antenna));
    return statusText;
}

void CSDARSTunerPresCtrl::printVersions()
{
    CHBTrace trace(&tracePrintVersions);
    CSDARSVersionList &versions = m_versions;
    for (int i = 0; i < versions.count(); ++i) {
        const CSDARSVersionInfo &info = versions[i];
        if (trace.isEnabled(64))
            trace.debug(sSystemGenIDVersionMajorRevMinorRevDescription,
                        info.system(), info.genId(), info.version(), info.majorRevision(), info.minorRevision(),
                        info.description());
    }
}
