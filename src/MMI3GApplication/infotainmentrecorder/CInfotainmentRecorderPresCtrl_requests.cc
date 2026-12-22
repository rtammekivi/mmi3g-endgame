/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN12CTriggerListC1Ev=0x0810f770 _ZN12CTriggerListD1Ev=0x08111b6c */
#include "CInfotainmentRecorderPresCtrl.h"

extern const CHBTraceInfo traceLogEnvironment __asm__("d_09d017e8");
extern const char textRequestEnableTrigger[] __asm__("s_096a4fc8");

void logClock(int hour, int minute, int second, unsigned char day, long long source, int time, int flags)
    __asm__("FUN_09027a18");
void logState(int component, int state, int value, int time, int flags) __asm__("FUN_09027ab0");
void logMessage(int component, int level, int code, int line, int count, int flags, const char *text, int time,
                int sequence) __asm__("FUN_09027ba0");

void CInfotainmentRecorderPresCtrl::requestLogClock(const unsigned char &hour, const unsigned char &minute,
                                                    const unsigned char &second, const unsigned char &day,
                                                    const unsigned &source)
{
    logClock(hour, minute, second, day, source, 0, 0);
}

void CInfotainmentRecorderPresCtrl::requestLogState(const int &component, const int &state, const int &value)
{
    logState(component, state, value, 0, 0);
}

void CInfotainmentRecorderPresCtrl::requestLogMessage(const int &component, const int &level, const int &code,
                                                      const int &line, const int &count, const int &flags,
                                                      const CHBString &text)
{
    logMessage(component, level, code, line, count, flags, text.text(), 0, 0);
}

void CInfotainmentRecorderPresCtrl::requestLogEnvironment(const unsigned &kind)
{
    CHBTrace trace(&traceLogEnvironment);
    switch (kind) {
    case 0:
    case 1:
        m_persistence->readInt(3, 0x30000c);
        break;
    case 2:
    case 3:
        m_persistence->readInt(3, 0x300003);
        break;
    }
}

void CInfotainmentRecorderPresCtrl::requestEnableTrigger(const int &enabled, const int &trigger)
{
    CHBTrace trace(&traceDsi);
    trace.info(textRequestEnableTrigger, trigger, enabled);
    if (trigger < TRIGGER_COUNT) {
        CTriggerList triggers;
        m_triggers[trigger] = enabled;
        triggers.insert(0, TRIGGER_COUNT, m_triggers);
        CSPHInfotainmentRecorderStub *stub = this;
        stub->updateTriggers(triggers);
        CPersistenceData data;
        for (int i = 0; i < TRIGGER_COUNT; i++) {
            int missing = -(m_triggers[i] == 0);
            char value = missing + 1;
            data.insert(i, 1, &value);
        }
        m_persistence->request(0x80000002, this);
        m_persistence->writeData(4, 0x3003, data);
        applyTriggers(m_triggers);
    }
}
