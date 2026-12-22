/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlAmFmRadio.h"

extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d04d08");
extern const char sRequestReadIntReadInt[] __asm__("s_096e4d80");

extern const char *sUnhandledKey __asm__("d_09a503fc");

void CEngineeringAccessPresCtrlAmFmRadio::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    int value = 0;
    m_status = ENG_OK;
    if (mSPHAMFMTunerProxyPtr && mSPHAMFMTunerEngineeringProxyPtr) {
        switch (key) {
        case 0x10008:
            value = mSPHAMFMTunerEngineeringProxyPtr->getAntennaMode(m_60);
            break;
        case 0x10014:
            value = mSPHAMFMTunerEngineeringProxyPtr->getTunerMode(m_60) == 1;
            break;
        case 0x1001c:
            value = mSPHAMFMTunerEngineeringProxyPtr->getTuningSteps(m_60).m_frequencies[0] / 100;
            break;
        case 0x1001d:
            value = mSPHAMFMTunerEngineeringProxyPtr->getTuningSteps(m_60).m_frequencies[1] / 100;
            break;
        case 0x1001e:
            value = mSPHAMFMTunerEngineeringProxyPtr->getTuningSteps(m_60).m_frequencies[2] / 100;
            break;
        case 0x10100:
            value = mSPHAMFMTunerEngineeringProxyPtr->getSignal(m_60).m_level;
            break;
        case 0x10101:
            value = mSPHAMFMTunerEngineeringProxyPtr->getSignal(m_60).m_quality >> 2;
            break;
        case 0x10210:
            value = mSPHAMFMTunerEngineeringProxyPtr->getModeStatus(m_60).m_mode;
            break;
        case 0x10513:
            value = mSPHAMFMTunerEngineeringProxyPtr->getReception(m_60).m_deviation;
            break;
        case 0x10706:
        case 0x10707:
        case 0x10708:
            break;
        case 0x10805:
            if (currentBand() == 1)
                value = mSPHAMFMTunerProxyPtr->getTunedStation(m_60).m_frequency / 100;
            else
                value = (unsigned)minimumFrequency(1) / 100;
            m_frequency = m_int * 100;
            break;
        case 0x10806:
            if (currentBand() == 3)
                value = mSPHAMFMTunerProxyPtr->getTunedStation(m_60).m_frequency;
            else
                value = minimumFrequency(3);
            break;
        case 0x10807:
            if (currentBand() == 4)
                value = mSPHAMFMTunerProxyPtr->getTunedStation(m_60).m_frequency;
            else
                value = minimumFrequency(4);
            break;
        case 0x1070a:
            value = mSPHAMFMTunerEngineeringProxyPtr->getSignal(m_60).m_level;
            break;
        case 0x10800:
            value = mSPHAMFMTunerEngineeringProxyPtr->getSignal(m_60).m_quality >> 2;
            break;
        case 0x10801:
            value = mSPHAMFMTunerEngineeringProxyPtr->getAntennaMode(m_60) != 2;
            break;
        case 0x10900:
            m_frequency = mSPHAMFMTunerProxyPtr->getTunedStation(m_60).m_frequency;
            value = (unsigned)m_frequency / 100;
            break;
        case 0x10901:
            switch (mSPHAMFMTunerProxyPtr->getStation(m_60).m_programmeTypeMask) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            case 4:
                value = 3;
                break;
            case 8:
                value = 4;
                break;
            case 16:
                value = 5;
                break;
            case 32:
                value = 6;
                break;
            case 64:
                value = 7;
                break;
            case 128:
                value = 8;
                break;
            default:
                value = 0;
                break;
            }
            break;
        case 0x10903:
            value = mSPHAMFMTunerProxyPtr->getStationNumber(m_60);
            break;
        case 0x10908:
            m_station = mSPHAMFMTunerEngineeringProxyPtr->getStationIds(m_60);
            value = m_stationSlot;
            break;
        case 0x10907:
            m_station = mSPHAMFMTunerEngineeringProxyPtr->getStationIds(m_60);
            switch (m_stationSlot) {
            case 1:
                value = m_station.m_ids[0];
                break;
            case 2:
                value = m_station.m_ids[1];
                break;
            case 3:
                value = m_station.m_ids[2];
                break;
            case 4:
                value = m_station.m_ids[3];
                break;
            }
        case 0x11028:
            value = mSPHAMFMTunerEngineeringProxyPtr->getLinking(m_60) != 0;
            break;
        case 0x11000:
            switch (mSPHAMFMTunerProxyPtr->getStation(m_60).m_programmeTypeMask) {
            case 0:
                value = 0;
                break;
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            case 4:
                value = 3;
                break;
            case 8:
                value = 4;
                break;
            case 16:
                value = 5;
                break;
            case 32:
                value = 6;
                break;
            case 64:
                value = 7;
                break;
            case 128:
                value = 8;
                break;
            default:
                value = 0;
                break;
            }
            break;
        case 0x11001:
            value = mSPHAMFMTunerProxyPtr->getStation(m_60).m_programmeNumber;
            break;
        case 0x11002:
            value = mSPHAMFMTunerProxyPtr->getStation(m_60).m_quality;
            break;
        case 0x1100b:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdStatus(m_60).m_status;
            break;
        case 0x11010:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdStatus(m_60).m_signalToNoise;
            break;
        case 0x11011:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdStatus(m_60).m_audioQuality;
            break;
        case 0x11012:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdStatus(m_60).m_blendControl;
            break;
        case 0x11013:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdStatus(m_60).m_errorRate;
            break;
        case 0x11014:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdCounters(m_60).m_frames;
            break;
        case 0x11015:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdCounters(m_60).m_errors;
            break;
        case 0x11016:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdCounters(m_60).m_mode;
            break;
        case 0x11017:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdCounters(m_60).m_symbols;
            break;
        case 0x11018:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdCounters(m_60).m_level;
            break;
        case 0x1102a:
            value = mSPHAMFMTunerEngineeringProxyPtr->getHdRadio(m_60) != 0;
            break;
        case 0x1102c:
            value = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_availableSubchannels;
            break;
        case 0x11032:
            value = mSPHAMFMTunerProxyPtr->getHdStation(m_60).m_subchannel;
            break;
        default:
            trace.warning(sRequestReadIntReadInt, sUnhandledKey);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    m_listener->responseReadInt(1, key, value, m_status);
}
