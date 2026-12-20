/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace18fc __asm__("d_09d0226c");
extern const CHBTraceInfo trace2964 __asm__("d_09d021c4");
extern const char sRequestReset[] __asm__("s_096ab5d0");
extern const char sResetDelayed[] __asm__("s_096ab600");
extern const char sPWM[] __asm__("s_096ab1ec");
extern const char sResetDelayedRbd[] __asm__("s_096ab658");
extern const char sWriteResponseOk[] __asm__("s_096abb6c");
extern const char sStartShutdownReceived[] __asm__("s_096abc84");
extern const char sRestartReceived[] __asm__("s_096abce4");
extern const char sOff2PwdValueRead[] __asm__("s_096abd44");
extern const char sPersistenceEventError[] __asm__("s_096abd6c");

void errorLog(const char *module, int line, const char *msg, int a, int b) __asm__("FUN_09027c40");

void COnOffFSMHandler::requestReset()
{
    CHBTrace trace(&trace18fc);
    int mode = m_data.getResetMode();
    trace.info(sRequestReset, mode);
    if (!m_data.getRbDiagnosisIsActive()) {
        switch (mode) {
        case 1:
            m_onOffDevCtrl->requestReset(3);
            break;
        case 2:
            m_onOffDevCtrl->requestReset(4);
            break;
        case 3:
        case 4:
            break;
        default:
            m_onOffDevCtrl->requestReset(6);
            break;
        }
        m_onOffDevCtrl->f848();
    } else {
        trace.info(sResetDelayed);
        errorLog(sPWM, 73, sResetDelayedRbd, 0, 0);
    }
}

void COnOffFSMHandler::processPersistenceEventDB(int updateId, int key)
{
    CHBTrace trace(&trace2964);
    if (m_persistence->error() == 0) {
        switch (updateId) {
        case (int)0x80000000:
            if (key == 0x2001) {
                trace.info(sWriteResponseOk, key);
                m_persistence->requestReadInt(4, 0x2001);
            } else if (key == 0x2002) {
                if (m_data.getCurrentPersistencyStatus()) {
                    m_data.setCurrentPersistencyStatus(2);
                    trace.info(sStartShutdownReceived);
                    COnOffFSMHandler *self = this;
                    setReclaims(self, 0);
                }
            } else if (key == 0x2003) {
                trace.info(sRestartReceived);
            }
            break;
        case (int)0x80000001:
            if (key == 0x2001) {
                m_off2PowerDownValue = m_persistence->intValue() * 1000;
                trace.info(sOff2PwdValueRead, m_off2PowerDownValue);
            }
            break;
        }
    } else {
        trace.error(sPersistenceEventError, updateId, key, m_persistence->error());
    }
}
