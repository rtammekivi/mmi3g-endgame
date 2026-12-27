/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementPresCtrl.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d01668");
extern const char textEventId[] __asm__("s_096a2f24");
extern const char textReadInt[] __asm__("s_096a2f34");
extern const char textReadError[] __asm__("s_096a2f80");
extern const char textCanceling[] __asm__("s_096a2fe4");
extern const char textResultOk[] __asm__("s_096a3030");
extern const char textLineCoding[] __asm__("s_096a3070");
extern const char textModelCoding[] __asm__("s_096a30b0");
extern const char textNeverExecuted[] __asm__("s_096a30ec");
extern const char textUnknownEvent[] __asm__("s_096a3110");

static inline bool isCodingKey(int flag)
{
    return flag > 0;
}

void CDisplayManagementPresCtrl::processPersistenceEvent(const CPersistenceMessage *msg)
{
    CHBTrace trace(&traceProcessEvent);
    if (m_pendingReads == 0) {
        CDisplayManagementPresCtrl *self = this;
        cancelNotification(0x80000001, self);
        return;
    }
    long long key = m_persistence->key();
    if (m_persistence->nameSpace() == 3) {
        int isLineCoding = key == 0x100004;
        int isModelCoding = key == 0x100006;
        if (isLineCoding || isModelCoding || m_persistence->key() == 0x100008) {
            if (trace.isEnabled(64))
                trace.debug(textEventId, msg->m_id);
            if (msg->m_id == (int)0x80000001) {
                trace.info(textReadInt);
                switch (msg->m_result) {
                case 0x204:
                case 0x205: {
                    trace.error(textReadError, msg->m_result);
                    trace.error(textCanceling);
                    CDisplayManagementPresCtrl *self = this;
                    cancelNotification(0x80000001, self);
                    m_pendingReads = 0;
                    CSPHSplashscreenStub::requestCheckSetSplashscreenFailed(0);
                    break;
                }
                case 0x200: {
                    trace.info(textResultOk);
                    int value = m_persistence->intValue();
                    if (isCodingKey(isLineCoding) == true) {
                        if (m_pendingReads > 0)
                            m_pendingReads--;
                        trace.info(textLineCoding, m_pendingReads);
                        m_lineCoding = value;
                    } else if (isCodingKey(isModelCoding) == true) {
                        if (m_pendingReads > 0)
                            m_pendingReads--;
                        trace.info(textModelCoding, m_pendingReads);
                        m_modelCoding = value;
                    } else if (key == 0x100008) {
                        if (m_pendingReads > 0)
                            m_pendingReads--;
                        trace.info(textModelCoding, m_pendingReads);
                        m_derivatCoding = value;
                    } else {
                        trace.warning(textNeverExecuted);
                    }
                    if (m_pendingReads == 0)
                        setSplashscreen();
                    break;
                }
                }
            } else {
                trace.warning(textUnknownEvent);
            }
        }
    }
}
