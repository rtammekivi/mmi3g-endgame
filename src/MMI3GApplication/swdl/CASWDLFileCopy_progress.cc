/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN26CASWDLFileCopyEventCreatorC1Ei=0x0864c374 _ZN26CASWDLFileCopyEventCreatorD1Ev=0x0864c33c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivdi3_i4=0x0804c428 */
#include "CASWDLFileCopy.h"
#include "CASWDLFileCopyEvent.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"

int accessFile(const char *name, int mode, int flags) __asm__("FUN_086e8cf8");

extern const char sSourceFile[] __asm__("s_095b1a48");
extern const char sProgress[] __asm__("s_095b1ca8");
extern const char sHBpersistenceSWDLSimulateFileCopyErrorTxt[] __asm__("s_095b1cc0");
extern const CHBTraceInfo copyTrace __asm__("d_09ce3660");

void CASWDLFileCopy::addProgress(unsigned bytes, int total, int isCopying)
{
    CHBTrace trace(&copyTrace);
    if (isCopying) {
        if (m_bytesCopied / m_checkpointInterval != (m_bytesCopied - bytes) / m_checkpointInterval)
            m_checkpointDue = 1;
        if (m_checkpointDue && (m_offset & 0xffff) == 0) {
            m_checkpointDue = 0;
            saveCheckpoint(0);
        }
    }
    m_position += bytes;
    if (m_position > m_total)
        hbAssertFailed(1080, sSourceFile);
    unsigned char progress = m_position * 100 / m_total;
    trace.info(sProgress, progress, m_position, m_total);
    if ((unsigned char)m_progress != progress) {
        if (accessFile(sHBpersistenceSWDLSimulateFileCopyErrorTxt, 0, 0) == 0)
            reportError(0xa4);
        m_progress = progress;
        CASWDLFileCopyEvent *event = CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::Progress).event();
        event->m_data.m_progress = m_progress;
        if (!m_info)
            hbAssertFailed(1098, sSourceFile);
        event->m_data.setInfo(*m_info);
        event->send();
    }
}
