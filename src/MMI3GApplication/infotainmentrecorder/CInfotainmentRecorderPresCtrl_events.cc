/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CInfotainmentRecorderPresCtrl.h"

extern const CHBTraceInfo traceProcessDiagnosticsEvent __asm__("d_09d01800");
extern const CHBTraceInfo traceProcessNetBlockInformationEvent __asm__("d_09d017f4");
extern const char textEnvironmentTimer[] __asm__("s_096a4d98");
extern const char textRecorderTimer[] __asm__("s_096a4db8");
extern const char recorderDevice[] __asm__("s_096a4dd8");
extern const char textRecorderReady[] __asm__("s_096a4df4");
extern const char textRecorderNotReady[] __asm__("s_096a4e00");
extern const char textLightOff[] __asm__("s_096a4e10");
extern const char textUnknownDiagnostics[] __asm__("s_096a4e44");
extern const char textNodeLost[] __asm__("s_096a4e78");
extern const char textNodeAdded[] __asm__("s_096a4e80");
extern const char textUnknownNetBlock[] __asm__("s_096a4e88");

int open(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int close(int fd) __asm__("FUN_0804d12c");
void logLightOff(int on, int time, int flags) __asm__("FUN_09028628");
void logNodeLost(int count, int time, int flags) __asm__("FUN_090286d4");
void logNodeAdded(int count, int time, int flags) __asm__("FUN_09028710");

void CInfotainmentRecorderPresCtrl::processTimerEvent(const CTimerMessage *msg)
{
    CHBTrace trace(&traceDsi);
    if (*msg->m_timer == m_environmentTimer) {
        trace.info(textEnvironmentTimer);
        m_persistence->readInt(3, 0x30000c);
        m_persistence->readInt(3, 0x300003);
    } else if (*msg->m_timer == m_recorderTimer) {
        trace.info(textRecorderTimer);
        int fd = open(recorderDevice, 2, 0666);
        if (fd >= 0) {
            close(fd);
            m_recorderReady = 1;
            trace.info(textRecorderReady);
            m_recorderTimer.stop();
        } else {
            trace.info(textRecorderNotReady);
        }
        if (m_recorderReady) {
            m_persistence->readData(3, 0x30000b);
            m_persistence->readData(3, 0x400008);
            m_persistence->request(0x80000001, this);
            m_persistence->readInt(3, 0x30000c);
            m_persistence->readInt(3, 0x300003);
        }
    }
}

void CInfotainmentRecorderPresCtrl::processDiagnosticsEvent(const CEventMessage *msg)
{
    CHBTrace trace(&traceProcessDiagnosticsEvent);
    if (msg->m_id == 0xc0000006) {
        if (m_diagnostics->lightOff()) {
            trace.info(textLightOff);
            logLightOff(1, 0, 0);
        }
    } else {
        trace.error(textUnknownDiagnostics, msg->m_id);
    }
}

void CInfotainmentRecorderPresCtrl::processNetBlockInformationEvent(const CEventMessage *msg)
{
    CHBTrace trace(&traceProcessNetBlockInformationEvent);
    if (msg->m_id == 0xc0000000) {
        unsigned char count = m_netBlock->nodeCount();
        if (count < m_nodeCount) {
            trace.info(textNodeLost);
            logNodeLost(count, 0, 0);
        } else {
            trace.info(textNodeAdded);
            logNodeAdded(count, 0, 0);
        }
        m_nodeCount = count;
    } else {
        trace.error(textUnknownNetBlock, msg->m_id);
    }
}
