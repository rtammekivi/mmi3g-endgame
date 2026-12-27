/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"
#include "keyless.h"

extern const CHBTraceInfo trace4d2c __asm__("d_09d021d0");
extern const char sPWM[] __asm__("s_096ab1ec");
extern const char sLastOnSaved[] __asm__("s_096accd4");
extern const char sLastOnWriteError[] __asm__("s_096accfc");
extern const char sLastOnWriteErrorLog[] __asm__("s_096acd30");
extern const char sHandlePersistenceDone[] __asm__("s_096acd5c");
extern const char sSystemResetSaved[] __asm__("s_096acd98");
extern const char sSystemResetWriteError[] __asm__("s_096acdc4");
extern const char sSystemResetWriteErrorLog[] __asm__("s_096ace00");
extern const char sSystemSettingsChanged[] __asm__("s_096ace34");
extern const char sLastOnReading[] __asm__("s_096ace88");
extern const char sLastOnActual[] __asm__("s_096acec4");
extern const char sLastOnNew[] __asm__("s_096acf00");
extern const char sLastOnReadError[] __asm__("s_096acf24");
extern const char sLastOnReadErrorLog[] __asm__("s_096acf58");
extern const char sVehicleModelLine[] __asm__("s_096acf84");
extern const char sOff1TimerValue[] __asm__("s_096acfbc");
extern const char sOff1TimerStop[] __asm__("s_096abaa4");
extern const char sOff1TimerStart[] __asm__("s_096acfd0");
extern const char sOff2TimerValue[] __asm__("s_096acff4");
extern const char sOff2TimerStop[] __asm__("s_096abb38");
extern const char sOff2TimerStart[] __asm__("s_096ac524");
extern const char sOff2TimerStart0[] __asm__("s_096ad008");
extern const char sStandbyTimerValue[] __asm__("s_096ad02c");
extern const char sStandbyTimerStop[] __asm__("s_096aae74");
extern const char sStandbyTimerStart[] __asm__("s_096aae8c");
extern const char sPowerDownDelayTimerValue[] __asm__("s_096ad044");
extern const char sDisablingPowerDownDelay[] __asm__("s_096abbd0");
extern const char sSystemSettingsBusy[] __asm__("s_096ad064");

void errorLog(const char *module, int line, const char *msg, int a, int b) __asm__("FUN_09027c40");
unsigned elapsedSince(const int &start) __asm__("FUN_088e6a4c");

static inline int testError(const int &error) { return *(const volatile int *)&error; }

void COnOffFSMHandler::processPersistenceEventData(int id, int key)
{
    CHBTrace trace(&trace4d2c);
    switch (id) {
    case (int)0x80000000:
        if (key == 0x130001) {
            if (testError(m_persistence->error()) == 0) {
                trace.info(sLastOnSaved);
            } else {
                trace.error(sLastOnWriteError, m_persistence->error());
                errorLog(sPWM, 69, sLastOnWriteErrorLog, 0, 0);
            }
            trace.info(sHandlePersistenceDone);
            m_owner->handlePersistenceDone(1);
        }
        if (key == 0x130000) {
            if (testError(m_persistence->error()) == 0) {
                trace.info(sSystemResetSaved);
            } else {
                trace.error(sSystemResetWriteError, m_persistence->error());
                errorLog(sPWM, 69, sSystemResetWriteErrorLog, 0, 0);
            }
        }
        break;
    case (int)0x80000002:
        if (key == 0x140021) {
            trace.info(sSystemSettingsChanged);
            m_persistence->requestReadData(3, 0x140021);
        }
        break;
    case (int)0x80000001:
        if (key == 0x130001) {
            trace.info(sLastOnReading, m_persistence->error());
            trace.info(sLastOnActual, m_1a4, m_1a8);
            if (testError(m_persistence->error()) == 0) {
                if (!m_1a8) {
                    m_1a4 = m_persistence->intValue() != 0;
                    m_1a8 = 1;
                    trace.info(sLastOnNew, m_1a4);
                }
            } else {
                trace.error(sLastOnReadError, m_persistence->error());
                errorLog(sPWM, 69, sLastOnReadErrorLog, 0, 0);
                if (!m_1a8) {
                    m_1a4 = 1;
                    m_1a8 = 1;
                }
            }
            if (m_1ac) {
                if (m_19c)
                    processEvent(6);
                else if (m_1a0)
                    processEvent(4);
                else if (startWithoutKey())
                    processEvent(EventWokeWithoutKey);
                m_1ac = 0;
            }
        }
        if (key == 0x100006) {
            if (m_persistence->error() == 0) {
                unsigned line = m_persistence->intValue();
                if (line <= 1)
                    m_vehicleModelD3 = 1;
                else
                    m_vehicleModelD3 = 0;
                trace.info(sVehicleModelLine, line, m_vehicleModelD3);
            }
        }
        break;
    case (int)0x80000003:
        if (key == 0x140021) {
            int error = m_persistence->error();
            if (error == 0) {
                m_persistData = m_persistence->m_data;
                int value = m_persistData[2] * 1000;
                trace.info(sOff1TimerValue, value);
                if (value != m_off1Value) {
                    m_off1Value = value;
                    if (m_off1Timer.isActive()) {
                        trace.info(sOff1TimerStop);
                        m_off1Timer.stop();
                        traceTimerStop(2, 0, 0);
                        trace.info(sOff1TimerStart, m_off1Value);
                        m_off1Timer.start(m_off1Value, 1);
                        traceTimerStart(2, m_off1Value, 0, 0);
                    }
                }
                value = m_persistData[3] * 1000;
                trace.info(sOff2TimerValue, value);
                if (value != m_off2Value) {
                    m_off2Value = value;
                    if (m_off2Timer.isActive()) {
                        trace.info(sOff2TimerStop);
                        m_off2Timer.stop();
                        traceTimerStop(3, 0, 0);
                        unsigned elapsed = elapsedSince(m_off2StartTime);
                        if (elapsed < (unsigned)m_off2Value) {
                            trace.info(sOff2TimerStart, m_off2Value - elapsed);
                            m_off2Timer.start(m_off2Value - elapsed, 1);
                            traceTimerStart(3, m_off2Value - elapsed, 0, 0);
                        } else {
                            trace.info(sOff2TimerStart0);
                            m_off2Timer.start(0, 1);
                            traceTimerStart(3, 0, 0, 0);
                        }
                    }
                }
                value = m_persistData[4] * 60000;
                trace.info(sStandbyTimerValue, value);
                if (value != m_standbyValue) {
                    m_standbyValue = value;
                    if (m_standbyTimer.isActive()) {
                        trace.info(sStandbyTimerStop);
                        m_standbyTimer.stop();
                        traceTimerStop(1, 0, 0);
                        if (m_standbyValue) {
                            trace.info(sStandbyTimerStart, m_standbyValue);
                            m_standbyTimer.start(m_standbyValue, 1);
                            traceTimerStart(1, m_standbyValue, 0, 0);
                        }
                    }
                }
                m_powerDownValue = m_persistData[5] * 60000;
                trace.info(sPowerDownDelayTimerValue, m_powerDownValue);
                if (!m_powerDownValue) {
                    trace.info(sDisablingPowerDownDelay);
                    m_data.setPowerDownDelayIsEnabled(0);
                }
                updateStandbyMinutes();
            } else if (error == 9) {
                trace.info(sSystemSettingsBusy);
                m_persistence->requestReadData(3, 0x140021);
            }
        }
        break;
    }
}
