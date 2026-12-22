/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CTVStationC1Ev=0x08474750 _ZN10CTVStationD1Ev=0x08474d64 */
#include "CTVHI01Adapters.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d78098");
extern const char msgTunedProgram[] __asm__("s_0994f634");
extern const char msgTunedProgramError[] __asm__("s_0994f668");
extern const char msgTunedProgramUnhandled[] __asm__("s_0994f6ac");
extern const char msgTunedProgramData[] __asm__("s_0994f6f8");
extern const char msgUpdateMute[] __asm__("s_0994f73c");
extern const char msgUpdateProgram[] __asm__("s_0994f7a8");
extern const char msgProgramTitles[] __asm__("s_0994f828");
extern const char msgProgramRow[] __asm__("s_0994f880");
extern const char msgFlagTitles[] __asm__("s_0994f8cc");
extern const char msgFlagRow[] __asm__("s_0994f948");
extern const char msgPresentEvent[] __asm__("s_0994f98c");
extern const char titleChannelName[] __asm__("s_0994f818");
extern const char titleTVType[] __asm__("s_0994f820");
extern const char titleNormArea[] __asm__("s_0994f860");
extern const char titlePid[] __asm__("s_0994f86c");
extern const char titleSystem[] __asm__("s_0994f870");
extern const char titleName[] __asm__("s_0994f878");
extern const char titleEpgFlag[] __asm__("s_0994f8c4");
extern const char titleTTFlag[] __asm__("s_0994f910");
extern const char titleAvailAF[] __asm__("s_0994f918");
extern const char titleDB1Flag[] __asm__("s_0994f920");
extern const char titleSelAF[] __asm__("s_0994f928");
extern const char titleDB2Flag[] __asm__("s_0994f930");
extern const char titleDB3Flag[] __asm__("s_0994f938");
extern const char titleCASInfo[] __asm__("s_0994f940");

void CChannelAdapter::processEventTunedProgramHybridTV(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgTunedProgram);
    switch (event->m_info.m_reason) {
    case CTVFuncEvent::Status: {
        handleTunedProgramHybridTVStatus(event);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgTunedProgramError);
        break;
    default:
        trace.error(msgTunedProgramUnhandled, event->m_info.m_reason);
        break;
    }
}

void CChannelAdapter::handleTunedProgramHybridTVStatus(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgTunedProgramData);
    if (event->m_info.m_recordPosition == 4) {
        trace.info(msgUpdateMute, event->m_info.m_recordPosition);
        m_stub->updateMuteStatus(
            NTVHI01Conversion::convertMOTVMuteStatusToSGTVMuteStatus(m_program->m_muteStatus.value()));
    } else {
        trace.info(msgUpdateProgram, event->m_info.m_recordPosition);
        CTVStation station;
        station.m_index = m_program->m_id.value();
        const CHBString &name = m_program->m_name.value();
        station.m_name = name;
        const CHBString &channelName = m_program->m_channelName.value();
        station.m_ensemble = channelName;
        station.m_state = NTVHI01Conversion::convertSTypeToTVType(m_program->m_type.value());
        station.m_preset = m_program->m_normArea.value();
        NTVHI01Conversion::convertTVNormAreaToSystem(station.m_signal, m_program->m_normArea.value());
        NTVHI01Conversion::convertMOVideoFormatToSGSystem(station.m_signal, m_program->m_videoFormat.value());
        station.m_flags.m_scrambled = m_program->m_availableAudio.value();
        station.m_flags.m_radio = m_program->m_selectedAudio.value();
        station.m_ids.m_ids[0] = m_program->m_epg.value();
        station.m_ids.m_ids[1] = m_program->m_teletext.value();
        station.m_ids.m_ids[2] = m_program->m_db1.value();
        station.m_ids.m_ids[3] = m_program->m_db2.value();
        station.m_ids.m_ids[4] = m_program->m_db3.value();
        station.m_standard = NTVHI01Conversion::convertMOCASInfoToSGCASInfo(m_program->m_casInfo.value());
        const CHBString &eventName = m_program->m_eventName.value();
        station.m_event.m_name = eventName;
        station.m_event.m_start.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_program->m_startHour.value());
        station.m_event.m_start.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_program->m_startMinute.value());
        station.m_event.m_end.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_program->m_endHour.value());
        station.m_event.m_end.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_program->m_endMinute.value());
        station.m_event.m_genre = m_program->m_genre.value();
        station.m_event.m_rating = m_program->m_rating.value();
        station.m_event.m_language = m_program->m_language.value();
        station.m_event.m_format = m_program->m_format.value();
        trace.info(msgProgramTitles, titlePid, titleName, titleChannelName, titleTVType, titleNormArea, titleSystem);
        trace.info(msgProgramRow, station.m_index, station.m_name.c_str(), station.m_ensemble.c_str(), station.m_state,
            station.m_preset, station.m_signal.m_standard, station.m_signal.m_quality, station.m_signal.m_locked);
        trace.info(msgFlagTitles, titleAvailAF, titleSelAF, titleEpgFlag, titleTTFlag, titleDB1Flag, titleDB2Flag,
            titleDB3Flag, titleCASInfo);
        trace.info(msgFlagRow, station.m_flags.m_scrambled, station.m_flags.m_radio, station.m_ids.m_ids[0],
            station.m_ids.m_ids[1], station.m_ids.m_ids[2], station.m_ids.m_ids[3], station.m_ids.m_ids[4],
            station.m_standard);
        trace.info(msgPresentEvent, station.m_event.m_name.c_str(), station.m_event.m_start.m_hour,
            station.m_event.m_start.m_minute, station.m_event.m_end.m_hour, station.m_event.m_end.m_minute,
            station.m_event.m_genre, station.m_event.m_rating, station.m_event.m_language, station.m_event.m_format);
        m_stub->updateMuteStatus(
            NTVHI01Conversion::convertMOTVMuteStatusToSGTVMuteStatus(m_program->m_muteStatus.value()));
        m_stub->updateTunedProgram(station);
    }
}
