/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CAMFMTunerStationC1Ev=0x08f6ca2c _ZN17CAMFMTunerStationD1Ev=0x08f6cb98 memcpy=0x08049910 */
#include "CGExclusiveActionHandler.h"

extern const CHBTraceInfo traceFinishWavebandSwitch __asm__("d_09cd9098");
extern const CHBTraceInfo traceFinishAutostore __asm__("d_09cd908c");
extern const char msgFinished[] __asm__("s_09493ae4");
extern const char msgWavebandNotUpdated[] __asm__("s_09493afc");
extern const char msgAudibleFM[] __asm__("s_09493b24");
extern const char msgAudibleSW[] __asm__("s_09493b38");
extern const char msgAudibleMW[] __asm__("s_09493b4c");
extern const char msgAudibleLW[] __asm__("s_09493b60");
extern const char msgAudibleWB[] __asm__("s_09493b74");
extern const char fileExclusiveActionHandler[] __asm__("s_09493a88");
extern const char msgUnknownWaveband[] __asm__("s_09493b88");
extern const char msgNotAudible[] __asm__("s_09493bb0");
extern const char msgSetWaveband[] __asm__("s_09493bdc");
extern const char msgKeepFM[] __asm__("s_09493bf4");
extern const char msgAutostore[] __asm__("s_09493c80");
extern const CHBTraceInfo traceStartWavebandSwitch __asm__("d_09cd9080");
extern const char msgSwitchTo[] __asm__("s_09493aac");
extern const char msgStartUnknownWaveband[] __asm__("s_09493abc");
extern const char msgUnknownSeekMode[] __asm__("s_09493c14");
extern const char msgBusyNotAborted[] __asm__("s_09493c34");
extern const char msgAbortNoSession[] __asm__("s_09493c5c");

void hbCheckFailed(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");

enum { NO_SINK = -2 };
enum { FUNCTION_HD_STATION_SELECT = 3235, NO_SESSION = 0xffff };

void CGExclusiveActionHandler::finishWavebandSwitch(const int &restart)
{
    CHBTrace trace(&traceFinishWavebandSwitch);
    int frequency = m_fblock->stationInfo()->frequency();
    trace.info(msgFinished, m_device->waveband(), frequency);
    if (m_device->waveband() != m_device->exclusive().waveband() &&
        m_device->exclusive().waveband() == m_device->wavebandOf(frequency)) {
        trace.warning(msgWavebandNotUpdated);
        m_device->setWaveband(m_device->exclusive().waveband());
    }
    if (m_device->configuration().isActive() && m_sink != NO_SINK) {
        switch (m_device->m_waveband) {
        case 0:
            trace.info(msgAudibleFM, m_sink);
            m_device->audio()->makeAudible(m_device->configuration().sourceFM(), m_sink);
            break;
        case 1:
            trace.info(msgAudibleSW, m_sink);
            m_device->audio()->makeAudible(m_device->configuration().sourceSW(), m_sink);
            break;
        case 2:
            trace.info(msgAudibleMW, m_sink);
            m_device->audio()->makeAudible(m_device->configuration().sourceMW(), m_sink);
            break;
        case 3:
            trace.info(msgAudibleLW, m_sink);
            m_device->audio()->makeAudible(m_device->configuration().sourceLW(), m_sink);
            break;
        case 4:
            trace.info(msgAudibleWB, m_sink);
            m_device->audio()->makeAudible(m_device->configuration().sourceWB(), m_sink);
            break;
        default:
            hbCheckFailed(232, fileExclusiveActionHandler, msgUnknownWaveband);
            break;
        }
    } else {
        trace.info(msgNotAudible);
    }
    m_device->storeStation();
    if (restart) {
        m_stub->updateActiveStation();
    } else if (!m_device->configuration().features().keepWaveband()) {
        trace.info(msgSetWaveband);
        m_device->exclusive().m_waveband = m_device->waveband();
        if (m_device->waveband() == 0 && m_stub->waveband()) {
            trace.info(msgKeepFM);
            if (m_device->lastStation().m_frequency)
                tuneFM(m_device->lastStation());
            else
                tuneFM(m_stub->m_lastStations.m_fm);
        }
    }
}

void CGExclusiveActionHandler::selectProgramTypes(const unsigned &mask)
{
    m_fblock->availableStations()->setProgramType0(mask >> 0 & 1);
    m_fblock->availableStations()->setProgramType1(mask >> 1 & 1);
    m_fblock->availableStations()->setProgramType2(mask >> 2 & 1);
    m_fblock->availableStations()->setProgramType3(mask >> 3 & 1);
    m_fblock->availableStations()->setProgramType4(mask >> 4 & 1);
    m_fblock->availableStations()->setProgramType5(mask >> 5 & 1);
    m_fblock->availableStations()->setProgramType6(mask >> 6 & 1);
    m_fblock->availableStations()->setProgramType7(mask >> 7 & 1);
    m_fblock->availableStations()->setProgramType8(mask >> 8 & 1);
    m_fblock->availableStations()->setProgramType9(mask >> 9 & 1);
    m_fblock->availableStations()->setProgramType10(mask >> 10 & 1);
    m_fblock->availableStations()->setProgramType11(mask >> 11 & 1);
    m_fblock->availableStations()->setProgramType12(mask >> 12 & 1);
    m_fblock->availableStations()->setProgramType13(mask >> 13 & 1);
    m_fblock->availableStations()->setProgramType14(mask >> 14 & 1);
    m_fblock->availableStations()->setProgramType15(mask >> 15 & 1);
    m_fblock->availableStations()->setProgramType16(mask >> 16 & 1);
    m_fblock->availableStations()->setProgramType17(mask >> 17 & 1);
    m_fblock->availableStations()->setProgramType18(mask >> 18 & 1);
    m_fblock->availableStations()->setProgramType19(mask >> 19 & 1);
    m_fblock->availableStations()->setProgramType20(mask >> 20 & 1);
    m_fblock->availableStations()->setProgramType21(mask >> 21 & 1);
    m_fblock->availableStations()->setProgramType22(mask >> 22 & 1);
    m_fblock->availableStations()->setProgramType23(mask >> 23 & 1);
    m_fblock->availableStations()->setProgramType24(mask >> 24 & 1);
    m_fblock->availableStations()->setProgramType25(mask >> 25 & 1);
    m_fblock->availableStations()->setProgramType26(mask >> 26 & 1);
    m_fblock->availableStations()->setProgramType27(mask >> 27 & 1);
    m_fblock->availableStations()->setProgramType28(mask >> 28 & 1);
    m_fblock->availableStations()->setProgramType29(mask >> 29 & 1);
    m_fblock->availableStations()->setProgramType30(mask >> 30 & 1);
    m_fblock->availableStations()->setProgramType31(mask >> 31);
}

void CGExclusiveActionHandler::finishAutostore()
{
    CHBTrace trace(&traceFinishAutostore);
    CAMFMTunerStationList &stations = m_stub->autostoreStations();
    CAMFMTunerStation station;
    stations.clear();
    if (m_device->configuration().features().autostoreKHz()) {
        CAutostoreListKHzFunction *list = m_fblock->autostoreListKHz();
        for (int i = 0; i < list->count() && list->frequency(i); i++) {
            station.set(list->frequency(i) / 1000, list->pi(i), list->name(i), list->quality(i), 0, 0, 0, 0, 0, 0, 0);
            stations.append(station);
            trace.info(msgAutostore, i, station.name().c_str(), station.frequency(), station.pi());
        }
    } else {
        if (!m_device->configuration().features().autostoreList())
            m_fblock->autostoreList()->removeNotification();
        CAutostoreListFunction *list = m_fblock->autostoreList();
        for (int i = 0; i < list->count() && list->frequency(i); i++) {
            station.set(list->frequency(i), list->pi(i), list->name(i), list->quality(i), 0, 0, 0, 0, 0, 0, 0);
            stations.append(station);
            trace.info(msgAutostore, i, station.name().c_str(), station.frequency(), station.pi());
        }
    }
    m_stub->updateActiveStation();
    m_stub->notifyAttribute(0xc0000003);
    m_stub->responseAutostore(0);
}

void CGExclusiveActionHandler::startWavebandSwitch(const int &waveband, const STuneStation &station)
{
    CHBTrace trace(&traceStartWavebandSwitch);
    trace.info(msgSwitchTo, waveband);
    switch (waveband) {
    case 0:
        m_fblock->waveband()->setBand(1);
        break;
    case 1:
        m_fblock->waveband()->setBand(2);
        m_fblock->waveband()->setRange(5);
        m_fblock->waveband()->setTuner(1);
        break;
    case 2:
        m_fblock->waveband()->setBand(2);
        m_fblock->waveband()->setRange(3);
        m_fblock->waveband()->setTuner(1);
        break;
    case 3:
        m_fblock->waveband()->setBand(2);
        m_fblock->waveband()->setRange(1);
        m_fblock->waveband()->setTuner(1);
        break;
    case 4:
        m_fblock->waveband()->setBand(4);
        break;
    default:
        hbCheckFailed(164, fileExclusiveActionHandler, msgStartUnknownWaveband);
        break;
    }
    m_fblock->waveband()->send();
    m_device->exclusive().setWaveband(waveband);
    m_device->exclusive().setSwitchStation(station);
    SExclusiveRequest request;
    request.m_type = 5;
    m_device->setExclusiveRequest(request);
}

void CGExclusiveActionHandler::startSeek(const int &mode)
{
    m_stub->updateSeek(1);
    m_seekFrequency = m_fblock->stationInfo()->frequency();
    m_seekPI = m_fblock->stationInfo()->pi();
    if (!m_programTypes) {
        switch (mode) {
        case 0:
            m_fblock->seek()->setMode(1);
            break;
        case 1:
            m_fblock->seek()->setMode(7);
            break;
        case 2:
            m_fblock->seek()->setMode(3);
            break;
        case 3:
            m_fblock->seek()->setMode(32);
            break;
        case 4:
            m_fblock->seek()->setMode(35);
            break;
        default:
            hbCheckFailed(396, fileExclusiveActionHandler, msgUnknownSeekMode);
            break;
        }
        m_fblock->seek()->send();
    } else {
        switch (mode) {
        case 0:
            m_fblock->availableStations()->setSeekMode(15);
            break;
        case 1:
            m_fblock->availableStations()->setSeekMode(21);
            break;
        case 2:
            m_fblock->availableStations()->setSeekMode(22);
            break;
        case 3:
            m_fblock->availableStations()->setSeekMode(32);
            break;
        case 4:
            m_fblock->availableStations()->setSeekMode(35);
            break;
        default:
            hbCheckFailed(427, fileExclusiveActionHandler, msgUnknownSeekMode);
            break;
        }
        selectProgramTypes(m_programTypes);
        m_fblock->availableStations()->send();
    }
    SExclusiveRequest request;
    request.m_type = 6;
    m_device->setExclusiveRequest(request);
}

void CGExclusiveActionHandler::abortSeek()
{
    if (m_device->configuration().features().band()) {
        if (m_fblock->seek()->m_mode.value() == 3 || m_fblock->availableStations()->m_mode.value() == 22) {
            m_fblock->tuneStation()->setFrequency(m_fblock->stationInfo()->frequency());
            m_fblock->tuneStation()->setPI(m_fblock->stationInfo()->m_pi.word());
        } else {
            m_fblock->tuneStation()->setFrequency(m_seekFrequency);
            m_fblock->tuneStation()->setPI(m_seekPI);
        }
        m_fblock->tuneStation()->send();
    } else if (m_device->configuration().isDualTuner()) {
        m_fblock->seek()->setMode(0);
        m_fblock->seek()->send();
    } else {
        if (m_fblock->seek()->m_mode.value() == 3 || m_fblock->availableStations()->m_mode.value() == 22)
            m_fblock->tuneFrequency()->setFrequency(m_fblock->stationInfo()->frequency());
        else
            m_fblock->tuneFrequency()->setFrequency(m_seekFrequency);
        m_fblock->tuneFrequency()->send();
    }
}

void CGExclusiveActionHandler::selectHDStation(const int &select, const SStationHD &station)
{
    if (m_device->configuration().isDualTuner()) {
        unsigned short session = m_device->findSession(FUNCTION_HD_STATION_SELECT);
        if (select) {
            if (session == NO_SESSION) {
                unsigned short created = m_fblock->hdStationSelect()->createSession();
                m_device->addSession(FUNCTION_HD_STATION_SELECT, created);
                int mode;
                if (station.m_frequency == 0 && station.m_pi == 0)
                    mode = 2;
                else
                    mode = station.m_pi == 0;
                m_fblock->hdStationSelect()->setMode(created, mode);
                m_fblock->hdStationSelect()->setPI(created, station.m_pi);
                m_fblock->hdStationSelect()->setFrequency(created, station.m_frequency);
                m_fblock->hdStationSelect()->setProgram(created, station.m_program);
                m_fblock->hdStationSelect()->start(created);
            } else {
                hbCheckFailed(666, fileExclusiveActionHandler, msgBusyNotAborted);
            }
        } else {
            if (session != NO_SESSION) {
                m_fblock->hdStationSelect()->abort(session);
                m_fblock->hdStationSelect()->start(session);
            } else {
                hbCheckFailed(678, fileExclusiveActionHandler, msgAbortNoSession);
            }
        }
    } else {
        if (select) {
            m_fblock->availabilityHD()->setFrequency(station.m_frequency);
            m_fblock->availabilityHD()->setProgram(station.m_program + 1);
            m_fblock->availabilityHD()->send();
        } else {
            m_fblock->availabilityHD()->selectAll();
            m_fblock->availabilityHD()->send();
        }
    }
    if (select) {
        SExclusiveRequest request;
        request.m_type = 9;
        m_device->setExclusiveRequest(request);
    }
}
