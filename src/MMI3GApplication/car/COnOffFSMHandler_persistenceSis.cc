/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace2804 __asm__("d_09d021dc");
extern const CHBTraceInfo trace3e68 __asm__("d_09d021f4");
extern const char sWriteResponseOk[] __asm__("s_096abb6c");
extern const char sTransportModeValueRead[] __asm__("s_096abb8c");
extern const char sPowerDownDelayActiveRead[] __asm__("s_096abbb0");
extern const char sDisablingPowerDownDelay[] __asm__("s_096abbd0");
extern const char sPersistenceEventSisError[] __asm__("s_096abc1c");
extern const char sDisableReclaims[] __asm__("s_096ac72c");
extern const char sStartupModeWrongState[] __asm__("s_096ac768");
extern const char sStartupMode[] __asm__("s_096ac4d4");
extern const char sNotFullyOperable[] __asm__("s_096ac794");
extern const char sSettingNotOperable[] __asm__("s_096ac7e0");
extern const char sStartStoring[] __asm__("s_096ac808");
extern const char sStoringStarted[] __asm__("s_096ac82c");
extern const char sStoringDone[] __asm__("s_096ac870");

void setPowerDownDelayActive(int active, int a, int b) __asm__("FUN_090287bc");

static inline int either(int a, int b) { return a | b; }

void COnOffFSMHandler::processPersistenceEventSIS(int updateId, int key)
{
    CHBTrace trace(&trace2804);
    if (m_persistence->error() == 0) {
        switch (updateId) {
        case (int)0x80000000:
            if (either(key == 0x2044b, key == 0x2059d)) {
                trace.info(sWriteResponseOk, key);
                m_persistence->requestReadInt(0, key);
            }
            break;
        case (int)0x80000001:
            switch (key) {
            case 0x2059d:
                m_transportModeValue = m_persistence->intValue() * 1000;
                trace.info(sTransportModeValueRead, m_transportModeValue);
                break;
            case 0x2044b:
                m_data.setPowerDownDelayIsEnabled(m_persistence->intValue() != 0);
                if (trace.isEnabled(64))
                    trace.debug(sPowerDownDelayActiveRead, m_data.getPowerDownDelayIsEnabled());
                if (!m_powerDownValue) {
                    trace.info(sDisablingPowerDownDelay);
                    m_data.setPowerDownDelayIsEnabled(0);
                }
                setPowerDownDelayActive(m_data.getPowerDownDelayIsEnabled(), 0, 0);
                break;
            }
            break;
        }
    } else {
        trace.error(sPersistenceEventSisError, updateId, key, m_persistence->error());
    }
}

void COnOffFSMHandler::restartFromShutdown(const int &transport)
{
    CHBTrace trace(&trace3e68);
    trace.info(sDisableReclaims);
    f3c5c(1);
    int state = m_persistencySys->m_state;
    int mode = m_persistencySys->startupMode();
    if (state != 2) {
        trace.warning(sStartupModeWrongState, state);
        mode = 0;
    }
    trace.info(sStartupMode, mode);
    if (transport)
        m_198 = 8;
    if (!mode) {
        m_data.setStorePersistence(mode);
        trace.info(sNotFullyOperable);
    } else if (!persistenceAllowed()) {
        m_data.setCurrentPersistencyStatus(2);
        m_data.setStorePersistence(1);
        m_274 = 1;
        COnOffFSMHandler *self = this;
        setReclaims(self, 0);
        trace.info(sSettingNotOperable);
    } else {
        int stored = m_data.getCurrentPersistencyStatus();
        if (stored == 0) {
            trace.info(sStartStoring);
            m_data.setStorePersistence(1);
            m_274 = stored;
            m_persistencySys->store(this);
            m_data.setCurrentPersistencyStatus(1);
        } else if (stored == 1) {
            trace.info(sStoringStarted);
            m_data.setStorePersistence(stored);
            set274(0);
        } else if (stored == 2) {
            trace.info(sStoringDone);
            m_data.setStorePersistence(0);
            m_274 = 1;
        }
    }
}
