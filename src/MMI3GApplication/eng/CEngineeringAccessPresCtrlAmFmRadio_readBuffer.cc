/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 atexit=0x0804bfac __tcf_0=0x0894d830 __tcf_1=0x0894cf10 _ZZN35CEngineeringAccessPresCtrlAmFmRadio17requestReadBufferERKxE6buffer=0x09d04d48 _ZGVZN35CEngineeringAccessPresCtrlAmFmRadio17requestReadBufferERKxE6buffer=0x09d04d3c _ZZN35CEngineeringAccessPresCtrlAmFmRadio17requestReadBufferERKxE4text=0x09d04d58 _ZGVZN35CEngineeringAccessPresCtrlAmFmRadio17requestReadBufferERKxE4text=0x09d04d34 _ZN17CAmFmHdErrorRatesC1ERKS_=0x09074f1e */
#include "CEngineeringAccessPresCtrlAmFmRadio.h"

extern const char sFormat[] __asm__("s_096e4e10");
extern const char sFormat2[] __asm__("s_096e4e14");
extern const char sFormat3[] __asm__("s_096e4e1c");
extern const char sFormat4[] __asm__("s_096e4e28");
extern const char s0x[] __asm__("s_096e4e2c");
extern const char s0x2[] __asm__("s_096e4e34");
extern const char sPidsBlk[] __asm__("s_096e4e3c");
extern const char sPidsBer[] __asm__("s_096e4e48");
extern const char sP3[] __asm__("s_096e4e54");
extern const char sP2[] __asm__("s_096e4e58");
extern const char sP1[] __asm__("s_096e4e5c");
extern const char sSpsMute[] __asm__("s_096e4e60");
extern const char sSpsDemute[] __asm__("s_096e4e6c");
extern const char sMps[] __asm__("s_096e4e78");
extern const char sAm[] __asm__("s_096e4e7c");
extern const char sRequestReadBufferReadBuffer[] __asm__("s_096e4e80");

extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d04cfc");
extern const char *sUnhandledKey __asm__("d_09a503fc");

void hbBufferAppendFlag(CHBList<char> *buffer, int on) __asm__("FUN_09079134");
const char *bandName(const int &band) __asm__("FUN_090738f0");
const char *programmeTypeName(const CAmFmStationRecord &station) __asm__("FUN_09073518");

static inline bool isSet(int flags, int mask)
{
    return (flags & mask) > 0;
}

static inline int hasFlag(int flags, int mask)
{
    return (flags & mask) != 0;
}

void CEngineeringAccessPresCtrlAmFmRadio::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    static CHBList<char> buffer;
    static CHBString text;
    hbBufferResize(&buffer, 0, 0);
    text.truncate(0);
    m_status = ENG_OK;
    if (mSPHAMFMTunerProxyPtr && mSPHAMFMTunerEngineeringProxyPtr) {
        switch (key) {
        case 0x10006: {
            const CAmFmStationRecord &station = mSPHAMFMTunerProxyPtr->getTunedStation(m_60);
            const CHBList<CAmFmTunerInfo> &tuners = mSPHAMFMTunerProxyPtr->getTuners(m_60);
            for (int i = 0; i < tuners.count(); ++i) {
                hbBufferAppend(&buffer, bandName(tuners[i].m_band));
                hbBufferAppend(&buffer, (int)tuners[i].m_maximum);
                hbBufferAppend(&buffer, (int)tuners[i].m_minimum);
                hbBufferAppend(&buffer, (int)tuners[i].m_step);
                hbBufferAppendFlag(&buffer, tuners[i].m_band == station.m_band);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10010: {
            const CAmFmStationRecord &station = mSPHAMFMTunerProxyPtr->getTunedStation(m_60);
            hbBufferAppend(&buffer, station.m_name);
            text.format(sFormat, station.m_id);
            hbBufferAppend(&buffer, text);
            text.format(sFormat2, station.m_programmeType, programmeTypeName(station));
            hbBufferAppend(&buffer, text);
            hbBufferAppendFlag(&buffer, isSet(station.m_flags, 2));
            hbBufferAppendFlag(&buffer, isSet(station.m_flags, 4));
            hbBufferAppendFlag(&buffer, isSet(station.m_flags, 8));
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10011: {
            const CHBList<CAmFmStationRecord> &stations = mSPHAMFMTunerProxyPtr->getStations(m_60);
            for (int i = 0; i < stations.count(); ++i) {
                const CAmFmStationRecord &station = stations[i];
                hbBufferAppend(&buffer, station.m_name);
                text.format(sFormat, station.m_id);
                hbBufferAppend(&buffer, text);
                hbBufferAppend(&buffer, (int)station.m_frequency);
                text.format(sFormat2, station.m_programmeType, programmeTypeName(station));
                hbBufferAppend(&buffer, text);
                text.format(sFormat3, hasFlag(station.m_flags, 2), hasFlag(station.m_flags, 4), hasFlag(station.m_flags, 8), hasFlag(station.m_flags, 16));
                hbBufferAppend(&buffer, text);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x1001b: {
            const CAmFmTuningSteps &steps = mSPHAMFMTunerEngineeringProxyPtr->getTuningSteps(m_60);
            hbBufferAppend(&buffer, 1);
            hbBufferAppend(&buffer, (int)steps.m_frequencies[0]);
            text.format(sFormat4, steps.m_modes[0]);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, 2);
            hbBufferAppend(&buffer, (int)steps.m_frequencies[1]);
            text.format(sFormat4, steps.m_modes[1]);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, 3);
            hbBufferAppend(&buffer, (int)steps.m_frequencies[2]);
            text.format(sFormat4, steps.m_modes[2]);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10106: {
            const CAmFmSignal &signal = mSPHAMFMTunerEngineeringProxyPtr->getSignal(m_60);
            hbBufferAppend(&buffer, (int)signal.m_level);
            hbBufferAppend(&buffer, (char)(signal.m_quality >> 2));
            hbBufferAppend(&buffer, (char)signal.m_multipath);
            hbBufferAppend(&buffer, (int)signal.m_secondLevel);
            hbBufferAppend(&buffer, (char)(signal.m_secondQuality >> 2));
            hbBufferAppend(&buffer, (char)signal.m_secondMultipath);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10211: {
            const CAmFmModeStatus &mode = mSPHAMFMTunerEngineeringProxyPtr->getModeStatus(m_60);
            hbBufferAppend(&buffer, (char)mode.m_mode);
            hbBufferAppend(&buffer, (int)mode.m_frequency);
            text.format(sFormat, mode.m_programme);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10212: {
            const CAmFmModeStatus &mode = mSPHAMFMTunerEngineeringProxyPtr->getModeStatus(m_60);
            hbBufferAppendFlag(&buffer, mode.m_flags[0]);
            hbBufferAppendFlag(&buffer, mode.m_flags[1]);
            hbBufferAppendFlag(&buffer, mode.m_flags[2]);
            hbBufferAppendFlag(&buffer, mode.m_flags[3]);
            hbBufferAppendFlag(&buffer, mode.m_flags[4]);
            hbBufferAppendFlag(&buffer, mode.m_flags[5]);
            hbBufferAppendFlag(&buffer, mode.m_flags[6]);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10213: {
            const CAmFmModeStatus &mode = mSPHAMFMTunerEngineeringProxyPtr->getModeStatus(m_60);
            hbBufferAppend(&buffer, (char)mode.m_antenna);
            hbBufferAppend(&buffer, (char)mode.m_tuner);
            text.format(s0x, mode.m_registers[0]);
            hbBufferAppend(&buffer, text);
            text.format(s0x, mode.m_registers[1]);
            hbBufferAppend(&buffer, text);
            text.format(s0x, mode.m_registers[2]);
            hbBufferAppend(&buffer, text);
            text.format(s0x, mode.m_registers[3]);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10309: {
            const CAmFmRegisters &registers = mSPHAMFMTunerEngineeringProxyPtr->getRegisters(m_60);
            text.format(s0x2, registers.m_status[0]);
            hbBufferAppend(&buffer, text);
            text.format(s0x2, registers.m_status[1]);
            hbBufferAppend(&buffer, text);
            text.format(s0x2, registers.m_status[2]);
            hbBufferAppend(&buffer, text);
            text.format(s0x2, registers.m_status[3]);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x1030a: {
            const CAmFmRegisters &registers = mSPHAMFMTunerEngineeringProxyPtr->getRegisters(m_60);
            hbBufferAppend(&buffer, (int)registers.m_address);
            text.format(s0x2, registers.m_control[0]);
            hbBufferAppend(&buffer, text);
            text.format(s0x2, registers.m_control[1]);
            hbBufferAppend(&buffer, text);
            text.format(s0x2, registers.m_control[2]);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x1040b: {
            const CAmFmRdsBlocks &rds = mSPHAMFMTunerEngineeringProxyPtr->getRdsBlocks(m_60);
            text.format(s0x, rds.m_programme);
            hbBufferAppend(&buffer, text);
            text.format(s0x, rds.m_alternative);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)rds.m_blocks);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x1040c: {
            const CAmFmRdsBlocks &rds = mSPHAMFMTunerEngineeringProxyPtr->getRdsBlocks(m_60);
            text.format(sFormat, rds.m_secondProgramme);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, rds.m_secondAlternative);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)rds.m_secondBlocks);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x1040d: {
            const CAmFmRdsBlocks &rds = mSPHAMFMTunerEngineeringProxyPtr->getRdsBlocks(m_60);
            text.format(sFormat, rds.m_groups[0]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, rds.m_groups[1]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, rds.m_groups[2]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, rds.m_groups[3]);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)rds.m_groupBlocks);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10514: {
            const CAmFmReception &reception = mSPHAMFMTunerEngineeringProxyPtr->getReception(m_60);
            hbBufferAppend(&buffer, (char)reception.m_deviation);
            text.format(sFormat, reception.m_blockErrors);
            hbBufferAppend(&buffer, text);
            hbBufferAppendFlag(&buffer, reception.m_stereo);
            hbBufferAppendFlag(&buffer, reception.m_mono);
            hbBufferAppendFlag(&buffer, reception.m_softMute);
            hbBufferAppendFlag(&buffer, reception.m_highCut);
            hbBufferAppendFlag(&buffer, reception.m_blend);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10515: {
            const CAmFmReception &reception = mSPHAMFMTunerEngineeringProxyPtr->getReception(m_60);
            hbBufferAppend(&buffer, (char)reception.m_multipath);
            text.format(sFormat, reception.m_noise[0]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, reception.m_noise[1]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, reception.m_noise[2]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, reception.m_noise[3]);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10516: {
            const CAmFmReception &reception = mSPHAMFMTunerEngineeringProxyPtr->getReception(m_60);
            text.format(sFormat, reception.m_syncErrors);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, reception.m_bitErrors);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, reception.m_quality[0]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, reception.m_quality[1]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, reception.m_quality[2]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, reception.m_quality[3]);
            hbBufferAppend(&buffer, text);
            text.format(sFormat, reception.m_quality[4]);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10607: {
            const CAmFmAlternativeNames &names = mSPHAMFMTunerEngineeringProxyPtr->getAlternativeNames(m_60);
            text.format(s0x, names.m_codes[0]);
            hbBufferAppend(&buffer, text);
            text.format(s0x, names.m_codes[1]);
            hbBufferAppend(&buffer, text);
            text.format(s0x, names.m_codes[2]);
            hbBufferAppend(&buffer, text);
            text.format(s0x, names.m_codes[3]);
            hbBufferAppend(&buffer, text);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10800: {
            const CAmFmSignal &signal = mSPHAMFMTunerEngineeringProxyPtr->getSignal(m_60);
            hbBufferAppend(&buffer, (int)signal.m_level);
            buffer.append(signal.m_quality >> 2);
            if (mSPHAMFMTunerEngineeringProxyPtr->getAntennaMode(m_60) == 2)
                buffer.append(0);
            else
                buffer.append(1);
            break;
        }
        case 0x10905: {
            CAmFmHdErrorRates rates(mSPHAMFMTunerEngineeringProxyPtr->getHdErrorRates(m_60));
            text.format(sPidsBlk);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)rates.m_pidsBlocks.m_blocks);
            hbBufferAppend(&buffer, (int)rates.m_pidsBlocks.m_errors);
            hbBufferAppend(&buffer, (int)rates.m_pidsBlocks.m_rate);
            text.format(sPidsBer);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)rates.m_pidsBits.m_blocks);
            hbBufferAppend(&buffer, (int)rates.m_pidsBits.m_errors);
            hbBufferAppend(&buffer, (int)rates.m_pidsBits.m_rate);
            text.format(sP3);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)rates.m_p3.m_blocks);
            hbBufferAppend(&buffer, (int)rates.m_p3.m_errors);
            hbBufferAppend(&buffer, (int)rates.m_p3.m_rate);
            text.format(sP2);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)rates.m_p2.m_blocks);
            hbBufferAppend(&buffer, (int)rates.m_p2.m_errors);
            hbBufferAppend(&buffer, (int)rates.m_p2.m_rate);
            text.format(sP1);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)rates.m_p1.m_blocks);
            hbBufferAppend(&buffer, (int)rates.m_p1.m_errors);
            hbBufferAppend(&buffer, (int)rates.m_p1.m_rate);
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x10909: {
            m_station = mSPHAMFMTunerEngineeringProxyPtr->getStationIds(m_60);
            text.format(sSpsMute);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)m_station.m_ids[0]);
            text.format(sSpsDemute);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)m_station.m_ids[1]);
            text.format(sMps);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)m_station.m_ids[2]);
            text.format(sAm);
            hbBufferAppend(&buffer, text);
            hbBufferAppend(&buffer, (int)m_station.m_ids[3]);
            hbBufferTerminate(&buffer);
            break;
        }
        default:
            trace.warning(sRequestReadBufferReadBuffer, sUnhandledKey);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    m_listener->responseReadBuffer(1, key, buffer, m_status);
}
