/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8SStationC1Ev=0x0907344c _ZN12STuneStationC1Ev=0x08445f9c _ZN12STuneStationD1Ev=0x08445fcc sprintf=0x0804bf58 */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo tracePrintFrequencyList __asm__("d_09cfa9d0");
extern const CHBTraceInfo tracePrintStationList __asm__("d_09cfa9dc");
extern const CHBTraceInfo traceCheckWaveband __asm__("d_09cfa9e8");
extern const CHBTraceInfo traceFMStationList __asm__("d_09cfab2c");
extern const char sErrorTextToLong[] __asm__("s_0962d3e4");
extern const char sNo[] __asm__("s_0962d3fc");
extern const char sEmpty[] __asm__("s_0962d120");
extern const char sNot[] __asm__("s_0962d400");
extern const char sIs[] __asm__("s_0962d408");
extern const char sRDSScrollingHD[] __asm__("s_0962d40c");
extern const char sFmt[] __asm__("s_0962d4b0");
extern const char sFmt2[] __asm__("s_0962d4b8");
extern const char sCheckWavebandPIIsValidAndFrequencyIs[] __asm__("s_0962d4c0");
extern const char sCheckWavebandLowerUpperFreq[] __asm__("s_0962d4fc");
extern const char sCheckWavebandWavebandFound[] __asm__("s_0962d530");
extern const char sCheckWavebandWavebandNOTFound[] __asm__("s_0962d554");
extern const char sStation[] __asm__("s_0962e230");

extern const CHBString trafficPrefix1 __asm__("d_09cfa9a8");
extern const CHBString trafficPrefix2 __asm__("d_09cfa9a4");
extern const CHBString trafficPrefix3 __asm__("d_09cfa9a0");
extern const CHBString trafficPrefix4 __asm__("d_09cfa99c");
extern const CHBString trafficPrefix5 __asm__("d_09cfa998");
extern char stationText[] __asm__("d_09cfaca0");
const char *getWavebandText(const SStation &station) __asm__("FUN_09073518");
extern "C" int sprintf(char *buf, const char *fmt, ...);
CHBString hbLeft(const CHBString &s, int n) __asm__("FUN_080793a8");

void SStation::set(const CHBString &name, int frequency, unsigned short pi, unsigned char subChannel, int waveband,
                   int rds, int tp, int ta, int music, int scrolling, int hd)
{
    this->name = name;
    this->frequency = frequency;
    this->pi = pi;
    this->subChannel = subChannel;
    this->waveband = waveband;
    if (!rds)
        getFlags().rds = 0;
    else
        getFlags().rds = 1;
    if (!tp)
        getFlags().tp = 0;
    else
        getFlags().tp = 1;
    if (!ta)
        getFlags().ta = 0;
    else
        getFlags().ta = 1;
    if (!music)
        getFlags().music = 0;
    else
        getFlags().music = 1;
    if (!scrolling)
        getFlags().scrolling = 0;
    else
        getFlags().scrolling = 1;
    if (!hd)
        getFlags().hd = 0;
    else
        getFlags().hd = 1;
}

int CAMFMTunerPresCtrl::isTrafficName(const CHBString &name, const int &hd)
{
    if (hd == 1)
        return 0;
    CHBString prefix = hbLeft(name, 3);
    if (prefix == trafficPrefix1 || prefix == trafficPrefix2 || prefix == trafficPrefix3 || prefix == trafficPrefix4
        || prefix == trafficPrefix5)
        return 1;
    return 0;
}

const char *CAMFMTunerPresCtrl::stationToString(const SStation &station)
{
    if ((unsigned)station.name.size() + 1 > 49)
        return sErrorTextToLong;
    unsigned short pi = station.pi;
    int frequency = station.frequency;
    const char *rds = !station.getFlags().rds ? sNo : sEmpty;
    const char *name = station.name.c_str();
    const char *scrolling = !station.getFlags().scrolling ? sNot : sEmpty;
    const char *hd = !station.getFlags().hd ? sNo : sIs;
    sprintf(stationText, sRDSScrollingHD, pi, frequency, rds,
            getWavebandText(station), name, scrolling, hd);
    return stationText;
}

int CAMFMTunerPresCtrl::replaceStationName(unsigned short pi, SStation &station)
{
    if (pi != 0) {
        CSPHAMFMTunerStub *stub = this;
        SStationList &list = stub->fmStations;
        for (int i = 0; i < list.count; i++) {
            SStation &known = list[i];
            if (known.pi == pi) {
                if (known.flags.hasRds() != 1)
                    break;
                station.name = known.name;
                return 1;
            }
        }
    }
    return 0;
}

void CAMFMTunerPresCtrl::printStationList(int waveband)
{
    CHBTrace trace(&tracePrintFrequencyList);
    SFrequencyList *list;
    if (waveband == WAVEBAND_MW)
        list = &mwStations;
    else if (waveband == WAVEBAND_LW)
        list = &lwStations;
    else
        list = 0;
    if (list != 0) {
        for (int i = 0; i < list->count; i++) {
            if (trace.isEnabled(64))
                trace.debug(sFmt, i, (*list)[i]);
        }
    }
}

void CAMFMTunerPresCtrl::printStationList()
{
    CHBTrace trace(&tracePrintStationList);
    CSPHAMFMTunerStub *stub = this;
    const SStationList &list = stub->fmStations;
    for (int i = 0; i < list.count; i++) {
        if (trace.isEnabled(64))
            trace.debug(sFmt2, i, stationToString(list.at(i)));
    }
}

static inline int isPiOnly(int frequency, unsigned short pi)
{
    return pi != 0 && frequency == 0;
}

int CAMFMTunerPresCtrl::checkWaveband(int frequency, unsigned short pi)
{
    CHBTrace trace(&traceCheckWaveband);
    if (isPiOnly(frequency, pi)) {
        trace.info(sCheckWavebandPIIsValidAndFrequencyIs);
        return WAVEBAND_FM;
    }
    if (frequency != 0) {
        SWavebandInfoList &list = wavebands;
        for (int i = 0; i < list.count; i++) {
            const SWavebandInfo &info = list[i];
            if (trace.isEnabled(64))
                trace.debug(sCheckWavebandLowerUpperFreq, info.lowerFrequency, info.upperFrequency,
                            frequency);
            if (info.lowerFrequency <= (unsigned)frequency && info.upperFrequency >= (unsigned)frequency) {
                if (trace.isEnabled(64))
                    trace.debug(sCheckWavebandWavebandFound, getWavebandName(info.waveband));
                return info.waveband;
            }
        }
    }
    trace.info(sCheckWavebandWavebandNOTFound);
    return WAVEBAND_UNKNOWN;
}

void CAMFMTunerPresCtrl::processFMStationList()
{
    CHBTrace trace(&traceFMStationList);
    if (m_fmListLocked == 0) {
        const CSGAMFMTunerProxy *tuner = m_tuner;
        const SDeviceStationList &list = tuner->fmStations;
        if (tuner->fmStationListStatus == 2) {
            SStation station;
            CSPHAMFMTunerStub *stub = this;
            stub->fmStations.clear();
            for (int i = 0; i < list.count; i++) {
                convertStation(list[i], station, WAVEBAND_FM);
                if (trace.isEnabled(64))
                    trace.debug(sStation, i, stationToString(station));
                stub->fmStations.append(station);
            }
            m_fmListReceived = 1;
            stub->notifyChanged(0xc0000002);
        }
    }
}
