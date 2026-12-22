/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlSignalC1Eii=0x08c7b6b0 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN12CSwdlTextCrcC1Ei=0x086c4c4c _ZN14CASWDLFileCopyC1ERiS0_S0_=0x0864d49c _ZN16CSwdlDirectIoMapC1Ev=0x0864d484 _ZN19CSwdlDirectIoBufferC1Ev=0x0864c48c _ZN24CASWDLFileCopyCheckpointC1Ev=0x0864c4ac _ZN7CHBListIhEC1Ev=0x08073e7c _ZN7CHBListImEixEi=0x0806baf8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV14CASWDLFileCopy=0x095b1a38 */
#include "CASWDLFileCopy.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"

extern const char sDIOUpdateChksumChecked[] __asm__("s_095b1c28");
extern const char sDIOUpdateChksumChecked2[] __asm__("s_095b1c54");
extern const char sDIOCRCOK0xChecked[] __asm__("s_095b1c84");
extern const CHBTraceInfo copyTrace __asm__("d_09ce3660");

CASWDLFileCopy::CASWDLFileCopy(int &stopping, int &failed, int &isDone)
    : m_stopping(stopping), m_failed(failed), m_isDone(isDone), m_restart(0), m_14(0), m_sourceClosed(0), m_fileFinished(0),
      m_isPostCheck(0), m_finished(0), m_crc(1), m_size(0), m_pending(0), m_remaining(0), m_checkCrc(0), m_writePending(0),
      m_bytesCopied(0), m_offset(0), m_checkpointDue(0), m_position(0), m_total(0), m_readPosition(0), m_writePosition(0),
      m_checkedBytes(0), m_checkedTotal(0), m_checkpointInterval(0), m_90(0), m_progress(200), m_fileSize(-1),
      m_sourceBlockSize(0), m_targetBlockSize(0), m_start(3, 0), m_checksumIndex(0), m_isDirectIo(0), m_resumeOffset(0),
      m_info(0), m_12c(3, 0), m_bytes0(0), m_184(0), m_buffer0(0), m_1c0(3, 0), m_bytes1(0), m_218(0), m_buffer1(0),
      m_done(3, 0), m_doneRaised(0), m_sourceFile(-1), m_targetFile(-1)
{
    m_metaInfoCrc = CASWDownloadCtrlDataContainer::instance()->metaInfoCrc();
}

int CASWDLFileCopy::checkCrc(int isDirectIo)
{
    CHBTrace trace(&copyTrace);
    if (m_info->m_checksums.count() <= m_checksumIndex) {
        trace.error(sDIOUpdateChksumChecked, m_info->m_checksums.count(), m_checksumIndex, m_checkedBytes, m_checkedTotal);
        reportError(isDirectIo ? 0x88 : 0x9b);
        return 0;
    }
    if (m_info->m_checksums[m_checksumIndex] != m_crc.value()) {
        const unsigned long &expected = m_info->m_checksums[m_checksumIndex];
        trace.error(sDIOUpdateChksumChecked2, expected, m_checksumIndex, m_crc.value(), m_checkedBytes,
                    m_checkedTotal);
        reportError(isDirectIo ? 0x8d : 0x9c);
        return 0;
    }
    if (trace.isEnabled(64))
        trace.debug(sDIOCRCOK0xChecked, m_crc.value(), m_checksumIndex, m_checkedBytes, m_checkedTotal);
    m_checkCrc = 0;
    m_checkedBytes = 0;
    m_checksumIndex++;
    m_crc.reset();
    saveCheckpoint(1);
    return 1;
}
