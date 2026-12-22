/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CTVEpgListC1Ev=0x0847516c _ZN10CTVEpgListD1Ev=0x08475114 _ZN12CTVEventInfoC1Ev=0x084748e0 _ZN12CTVEventInfoD1Ev=0x084750e4 _ZN10CTVEpgInfoC1Ev=0x084749ec _ZN10CTVEpgInfoD1Ev=0x08474d94 */
#include "CTVHI01Adapters.h"

extern const CHBTraceInfo traceRequest __asm__("d_09d78044");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d78038");
extern const char msgSetEpgMode[] __asm__("s_0994dffc");
extern const char msgGetDetails[] __asm__("s_0994e028");
extern const char msgGetDetailsBadPid[] __asm__("s_0994e064");
extern const char msgGetDetailsBadType[] __asm__("s_0994e0a4");
extern const char msgEpgModeStatus[] __asm__("s_0994e0e4");
extern const char msgEpgModeError[] __asm__("s_0994e110");
extern const char msgEpgModeUnhandled[] __asm__("s_0994e144");
extern const char msgProgressStatus[] __asm__("s_0994e180");
extern const char msgProgressError[] __asm__("s_0994e1b8");
extern const char msgProgressUnhandled[] __asm__("s_0994e1f0");
extern const char msgListStatus[] __asm__("s_0994e230");
extern const char msgListError[] __asm__("s_0994e268");
extern const char msgListUnhandled[] __asm__("s_0994e2a0");
extern const char msgDetailsStatus[] __asm__("s_0994e2e0");
extern const char msgDetailsError[] __asm__("s_0994e308");
extern const char msgDetailsUnhandled[] __asm__("s_0994e344");
extern const char msgDetailsHeader[] __asm__("s_0994e3b0");
extern const char msgDetailsCurrentTitles[] __asm__("s_0994e3f0");
extern const char msgDetailsRow[] __asm__("s_0994e444");
extern const char msgDetailsCurrentPage[] __asm__("s_0994e490");
extern const char msgDetailsText[] __asm__("s_0994e394");
extern const char msgDetailsNextTitles[] __asm__("s_0994e4b8");
extern const char msgDetailsNextPage[] __asm__("s_0994e508");
extern const char titleStop[] __asm__("s_0994e384");
extern const char titleCDescr[] __asm__("s_0994e38c");
extern const char titleCADescr[] __asm__("s_0994e3e0");
extern const char titlePRDescr[] __asm__("s_0994e3e8");
extern const char titleNowInfo[] __asm__("s_0994e430");
extern const char titleStart[] __asm__("s_0994e43c");
extern const char titleNext1Info[] __asm__("s_0994e4f8");
extern const char msgListRecord[] __asm__("s_0994e540");
extern const char msgListTitles[] __asm__("s_0994e5ac");
extern const char msgListRow[] __asm__("s_0994e608");
extern const char titleStatName[] __asm__("s_0994e58c");
extern const char titleTime[] __asm__("s_0994e598");
extern const char titleListNextInfo[] __asm__("s_0994e5a0");
extern const char titlePid[] __asm__("s_0994e5fc");
extern const char titleTVType[] __asm__("s_0994e600");

void CEpgAdapter::requestSetTVEpgMode(const int &mode)
{
    CHBTrace trace(&traceRequest);
    trace.info(msgSetEpgMode, mode);
    if (mode) {
        m_progress->setNotification();
        m_list->setNotification();
    } else {
        m_progress->clearNotification();
        m_list->clearNotification();
    }
    m_mode->setMode(mode);
    m_mode->setGet();
    m_mode->send(0);
}

void CEpgAdapter::requestGetTVEpgDetailData(const unsigned &programId, const int &type)
{
    CHBTrace trace(&traceRequest);
    trace.info(msgGetDetails, programId, type);
    if (!m_details->setProgramId(programId)) {
        trace.error(msgGetDetailsBadPid, programId);
    } else if (!m_details->setStationType(NTVHI01Conversion::convertTVTypeToSType(type))) {
        trace.error(msgGetDetailsBadType, NTVHI01Conversion::convertTVTypeToSType(type));
    } else {
        m_details->setGet();
        m_details->send(1);
    }
}

void CEpgAdapter::processEventTVEpgMode(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_info.m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgEpgModeStatus, m_mode->m_value.value());
        int mode = m_mode->m_value.value();
        m_stub->updateEpgMode(mode);
        m_stub->responseEpgMode(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgEpgModeError);
        m_stub->responseEpgMode(0);
        break;
    default:
        trace.error(msgEpgModeUnhandled, event->m_info.m_reason);
        break;
    }
}

void CEpgAdapter::processEventTVEpgProgress(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_info.m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgProgressStatus, m_progress->m_value.value());
        unsigned char progress = m_progress->m_value.value();
        m_stub->updateEpgProgress(progress);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgProgressError);
        break;
    default:
        trace.error(msgProgressUnhandled, event->m_info.m_reason);
        break;
    }
}

void CEpgAdapter::processEventTVEpgDataList(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_info.m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgListStatus);
        handleTVEpgListDataStatus(event);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgListError);
        break;
    default:
        trace.error(msgListUnhandled, event->m_info.m_reason);
        break;
    }
}

void CEpgAdapter::processEventTVEpgDetailData(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_info.m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgDetailsStatus);
        handleTVEpgDetailDataStatus(event);
        m_stub->responseEpgDetails(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgDetailsError);
        m_stub->responseEpgDetails(0);
        break;
    default:
        trace.error(msgDetailsUnhandled, event->m_info.m_reason);
        break;
    }
}

void CEpgAdapter::handleTVEpgListDataStatus(CTVFuncEvent *)
{
    CHBTrace trace(&traceProcessEvent);
    CTVEpgList list;
    CTVEventInfo info;
    for (int i = 0; i < m_list->m_size; i++) {
        trace.info(msgListRecord, i, m_list->m_size);
        info.m_index = m_list->getId(m_list->m_id, i);
        info.m_status = NTVHI01Conversion::convertSTypeToTVType(m_list->getByte(m_list->m_type, i));
        info.m_station = m_list->getString(m_list->m_station, i);
        info.m_current.m_name = m_list->getString(m_list->m_currentName, i);
        info.m_current.m_start.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_list->getByte(m_list->m_currentStartHour, i));
        info.m_current.m_start.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_list->getByte(m_list->m_currentStartMinute, i));
        info.m_current.m_end.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_list->getByte(m_list->m_currentEndHour, i));
        info.m_current.m_end.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_list->getByte(m_list->m_currentEndMinute, i));
        info.m_next.m_name = m_list->getString(m_list->m_nextName, i);
        info.m_next.m_start.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_list->getByte(m_list->m_nextStartHour, i));
        info.m_next.m_start.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_list->getByte(m_list->m_nextStartMinute, i));
        info.m_next.m_end.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_list->getByte(m_list->m_nextEndHour, i));
        info.m_next.m_end.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_list->getByte(m_list->m_nextEndMinute, i));
        trace.info(msgListTitles, titlePid, titleTVType, titleStatName, titleNowInfo, titleTime, titleTime, titleListNextInfo,
            titleTime, titleTime);
        trace.info(msgListRow, info.m_index, info.m_status, info.m_station.c_str(), info.m_current.m_name.c_str(),
            info.m_current.m_start.m_hour, info.m_current.m_start.m_minute, info.m_current.m_end.m_hour,
            info.m_current.m_end.m_minute, info.m_next.m_name.c_str(), info.m_next.m_start.m_hour,
            info.m_next.m_start.m_minute, info.m_next.m_end.m_hour, info.m_next.m_end.m_minute, i);
        list.append(info);
    }
    m_stub->updateEpgList(list);
}

void CEpgAdapter::handleTVEpgDetailDataStatus(CTVFuncEvent *)
{
    CHBTrace trace(&traceProcessEvent);
    CTVEpgInfo info;
    info.m_index = m_details->m_id.value();
    info.m_status = NTVHI01Conversion::convertSTypeToTVType(m_details->m_type.value());
    info.m_current.m_name = m_details->m_current.m_name.value();
    info.m_current.m_start.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_details->m_current.m_startHour.value());
    info.m_current.m_start.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_details->m_current.m_startMinute.value());
    info.m_current.m_end.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_details->m_current.m_endHour.value());
    info.m_current.m_end.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_details->m_current.m_endMinute.value());
    info.m_current.m_rating = m_details->m_current.m_rating.value();
    info.m_current.m_format = m_details->m_current.m_format.value();
    info.m_current.m_genre = m_details->m_current.m_genre.value();
    info.m_current.m_title = m_details->m_current.m_title.value();
    info.m_current.m_subtitle = m_details->m_current.m_subtitle.value();
    info.m_current.m_description = m_details->m_current.m_description.value();
    info.m_current.m_extended = m_details->m_current.m_extended.value();
    info.m_next.m_name = m_details->m_next.m_name.value();
    info.m_next.m_start.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_details->m_next.m_startHour.value());
    info.m_next.m_start.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_details->m_next.m_startMinute.value());
    info.m_next.m_end.m_hour = NTVHI01Conversion::convertBcdToDecimal(m_details->m_next.m_endHour.value());
    info.m_next.m_end.m_minute = NTVHI01Conversion::convertBcdToDecimal(m_details->m_next.m_endMinute.value());
    info.m_next.m_rating = m_details->m_next.m_rating.value();
    info.m_next.m_format = m_details->m_next.m_format.value();
    info.m_next.m_genre = m_details->m_next.m_genre.value();
    info.m_next.m_title = m_details->m_next.m_title.value();
    info.m_next.m_subtitle = m_details->m_next.m_subtitle.value();
    info.m_next.m_description = m_details->m_next.m_description.value();
    info.m_next.m_extended = m_details->m_next.m_extended.value();
    trace.info(msgDetailsHeader, info.m_index, info.m_status);
    trace.info(msgDetailsCurrentTitles, titleNowInfo, titleStart, titleStop, titleCDescr, titlePRDescr, titleCADescr);
    trace.info(msgDetailsRow, info.m_current.m_name.c_str(), info.m_current.m_start.m_hour, info.m_current.m_start.m_minute,
        info.m_current.m_end.m_hour, info.m_current.m_end.m_minute, info.m_current.m_rating, info.m_current.m_format,
        info.m_current.m_genre);
    trace.info(msgDetailsCurrentPage);
    trace.info(msgDetailsText, info.m_current.m_title.c_str());
    trace.info(msgDetailsNextTitles, titleNext1Info, titleStart, titleStop, titleCDescr, titlePRDescr, titleCADescr);
    trace.info(msgDetailsRow, info.m_next.m_name.c_str(), info.m_next.m_start.m_hour, info.m_next.m_start.m_minute,
        info.m_next.m_end.m_hour, info.m_next.m_end.m_minute, info.m_next.m_rating, info.m_next.m_format,
        info.m_next.m_genre);
    trace.info(msgDetailsNextPage);
    trace.info(msgDetailsText, info.m_next.m_title.c_str());
    m_stub->updateEpgDetails(info);
}
