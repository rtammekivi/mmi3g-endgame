/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTVProgramListC1Ev=0x08475090 _ZN14CTVProgramListD1Ev=0x08475038 _ZN10CTVProgramC1Ev=0x08474848 _ZN9CHBStringD1Ev=0x08077774 _ZN10CTVEwsListC1Ev=0x084754dc _ZN10CTVEwsListD1Ev=0x0847521c _ZN11CTVTeletextC1Ev=0x08475474 _ZN11CTVPageListD1Ev=0x080624a4 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CTVHI01Adapters.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d780c8");
extern const char msgBrowserList[] __asm__("s_0994fc64");
extern const char msgBrowserListStatus[] __asm__("s_0994fca8");
extern const char msgBrowserListReason[] __asm__("s_0994fcf8");
extern const char msgBrowserListUnhandled[] __asm__("s_0994fd44");
extern const char msgEwsList[] __asm__("s_0994fd90");
extern const char msgEwsListStatus[] __asm__("s_0994fdc8");
extern const char msgEwsListError[] __asm__("s_0994fe0c");
extern const char msgEwsListUnhandled[] __asm__("s_0994fe4c");
extern const char msgListPosition[] __asm__("s_0994fe8c");
extern const char msgListComplete[] __asm__("s_0994feec");
extern const char msgListTitles[] __asm__("s_0994ff50");
extern const char msgListRow[] __asm__("s_0994ff94");
extern const char titleTVType[] __asm__("s_0994ff48");
extern const char titleArea[] __asm__("s_0994ff80");
extern const char titlePid[] __asm__("s_0994ff88");
extern const char titleName[] __asm__("s_0994ff8c");
extern const char msgEwsTitles[] __asm__("s_0995000c");
extern const char msgEwsOddLength[] __asm__("s_09950058");
extern const char msgEwsRow[] __asm__("s_099500b0");
extern const char titleEwsType[] __asm__("s_0994ffe0");
extern const char titleEwsArea[] __asm__("s_0994ffe8");
extern const char titleEwsCodes[] __asm__("s_0994fff0");
extern const char titleEwsTime[] __asm__("s_09950004");

void CProgramListAdapter::processEventBrowserListHybridTV(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgBrowserList, event->m_info.m_reason);
    switch (event->m_info.m_reason) {
    case CTVFuncEvent::Status:
        trace.info(msgBrowserListStatus);
        handleBrowserListHybridTVStatus(event);
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 26:
        trace.error(msgBrowserListReason, event->m_info.m_reason);
        break;
    default:
        trace.error(msgBrowserListUnhandled, event->m_info.m_reason);
        break;
    }
}

void CProgramListAdapter::processEventEWSList(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgEwsList, event->m_info.m_reason);
    switch (event->m_info.m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgEwsListStatus);
        handleEWSListStatus(event);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgEwsListError);
        break;
    default:
        trace.error(msgEwsListUnhandled, event->m_info.m_reason);
        break;
    }
}

void CProgramListAdapter::handleBrowserListHybridTVStatus(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    const CTVFuncInfo &position = event->m_info;
    trace.info(msgListPosition, position.m_arrayPosition, position.m_recordPosition, m_programs->m_size);
    trace.info(msgListComplete, m_programs->m_size);
    trace.info(msgListTitles, titlePid, titleName, titleTVType, titleArea);
    CTVProgramList programs;
    CTVProgram program;
    for (int i = 0; i < m_programs->m_size; i++) {
        program.m_id = m_programs->getId(m_programs->m_id, i);
        program.m_name = m_programs->getString(m_programs->m_name, i);
        program.m_type = NTVHI01Conversion::convertSTypeToTVType(m_programs->getByte(m_programs->m_type, i));
        program.m_area = m_programs->getByte(m_programs->m_area, i);
        trace.info(msgListRow, program.m_id, program.m_name.c_str(), program.m_type, program.m_area, i);
        programs.append(program);
    }
    m_stub->updateProgramList(programs);
}

void CProgramListAdapter::handleEWSListStatus(CTVFuncEvent *)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgEwsTitles, titlePid, titleEwsTime, titleEwsType, titleEwsArea, titleEwsCodes);
    CTVEwsList messages;
    CTVTeletext message;
    CHBMessageStream stream;
    stream.clear();
    stream = m_ews->m_value.value();
    unsigned short count;
    stream.readShort(count);
    while (stream.available()) {
        stream.readInt(message.m_page);
        stream.readByte(message.m_time.m_hour);
        stream.readByte(message.m_time.m_minute);
        stream.readByte(message.m_time.m_second);
        unsigned char type;
        stream.readByte(type);
        message.m_status = NTVHI01Conversion::convertMOEWSTypeToSGEWSType(type);
        unsigned char area;
        stream.readByte(area);
        message.m_language = NTVHI01Conversion::convertMOEWSAreaToSGEWSArea(area);
        unsigned char length;
        stream.readByte(length);
        unsigned codes = length / 2;
        if (length % 2)
            trace.error(msgEwsOddLength, length);
        message.m_pages.resize(0, 0);
        for (unsigned short i = 0; i < codes; i++) {
            unsigned short code;
            stream.readShort(code);
            message.m_pages.append(code);
        }
        trace.info(msgEwsRow, message.m_page, message.m_time.m_hour, message.m_time.m_minute, message.m_time.m_second,
            message.m_status, message.m_language, message.m_pages.count());
        messages.append(message);
    }
    m_stub->updateEwsList(messages);
}
