/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 atexit=0x0804bfac __tcf_0=0x0893dcb8 _ZZN29CEngineeringAccessPresCtrlTim17requestReadBufferERKxE6buffer=0x09d04a3c _ZGVZN29CEngineeringAccessPresCtrlTim17requestReadBufferERKxE6buffer=0x09d04a30 _ZZN29CEngineeringAccessPresCtrlTim17requestReadBufferERKxE4text=0x09d04a4c _ZGVZN29CEngineeringAccessPresCtrlTim17requestReadBufferERKxE4text=0x09d04a28 __tcf_1=0x0893d8b4 */
#include "CEngineeringAccessPresCtrlTim.h"

extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d049fc");
extern const char sRequestReadBufferKey[] __asm__("s_096dd92c");
extern const char sListSizeFreqListSize[] __asm__("s_096dd94c");
extern const char sFormat[] __asm__("s_096dd970");
extern const char sFormat2[] __asm__("s_096dd974");
extern const char sFormat3[] __asm__("s_096dd97c");
extern const char sAddListElement[] __asm__("s_096dd988");
extern const char sInactive[] __asm__("s_096dd99c");
extern const char sActive[] __asm__("s_096dd9a8");
extern const char sRequestReadBuffer[] __asm__("s_096dd9b0");

extern const char *sTimClassName __asm__("d_09a503d4");
extern const char *sTimInvalidKey __asm__("d_09a503c0");

void CEngineeringAccessPresCtrlTim::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    trace.info(sRequestReadBufferKey, sTimClassName, key);
    static CHBList<char> buffer;
    static CHBString text;
    hbBufferResize(&buffer, 0, 0);
    m_status = ENG_OK;
    if (mSPHTIMTunerProxyPtr && mSPHTIMTunerEngineeringProxyPtr) {
        switch (key) {
        case 0x7000a: {
            CHBList<CTimMessage> &messages = mSPHTIMTunerProxyPtr->getMessages(m_60);
            CHBList<CTimFrequency> &frequencies = mSPHTIMTunerEngineeringProxyPtr->getFrequencies(m_60);
            if (trace.isEnabled(64))
                trace.debug(sListSizeFreqListSize, messages.count(), frequencies.count());
            for (int i = 0; i < messages.count(); ++i) {
                CTimMessage &message = messages[i];
                text.format(sFormat, message.m_programme);
                hbBufferAppend(&buffer, text);
                hbBufferAppend(&buffer, message.m_name);
                text.format(sFormat2, message.m_day, message.m_month);
                hbBufferAppend(&buffer, text);
                text.format(sFormat3, message.m_startHour, message.m_startMinute, message.m_startSecond);
                hbBufferAppend(&buffer, text);
                text.format(sFormat3, message.m_durationHours, message.m_durationMinutes, message.m_durationSeconds);
                hbBufferAppend(&buffer, text);
                if (i < frequencies.count())
                    hbBufferAppend(&buffer, (int)frequencies[i].m_frequency);
                else
                    hbBufferAppend(&buffer, 0);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        case 0x70009: {
            CHBList<CTimProgramme> &programmes = mSPHTIMTunerProxyPtr->getProgrammes(m_60);
            for (int i = 0; i < programmes.count(); ++i) {
                trace.info(sAddListElement, i);
                CTimProgramme &programme = programmes[i];
                text.format(sFormat, programme.m_programme);
                hbBufferAppend(&buffer, text);
                text.format(sFormat2, programme.m_hour, programme.m_minute);
                hbBufferAppend(&buffer, text);
                hbBufferAppend(&buffer, programme.m_active == 0 ? sInactive : sActive);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        default:
            trace.warning(sRequestReadBuffer, sTimClassName, sTimInvalidKey);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    m_listener->responseReadBuffer(1, key, buffer, m_status);
}
