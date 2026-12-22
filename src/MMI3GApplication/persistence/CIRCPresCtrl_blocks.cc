/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivsi3_i4=0x0804a33c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceBlocks __asm__("d_09d02ffc");
extern const char textBlocks[] __asm__("s_096b375c");
extern const char textFunctionFound[] __asm__("s_096b3780");
extern const char textInRange[] __asm__("s_096b37bc");
extern const char textFirstBlock[] __asm__("s_096b3810");
extern const char textLastBlock[] __asm__("s_096b3848");
extern const char textBlockCount[] __asm__("s_096b387c");

bool CIRCPresCtrl::calculateBlockToSend()
{
    CHBTrace trace(&traceBlocks);
    trace.info(textBlocks);
    for (int i = 0; i < m_files.size(); i++) {
        if (m_files.at(i).m_id == m_transfer.m_function && m_files.at(i).m_blockSize != 0) {
            trace.info(textFunctionFound);
            if (m_transfer.m_offset + m_transfer.m_length <= m_files.at(i).m_size) {
                trace.info(textInRange);
                m_transfer.m_firstBlock = m_transfer.m_offset / m_files.at(i).m_blockSize;
                trace.info(textFirstBlock, m_transfer.m_firstBlock);
                m_transfer.m_lastBlock =
                    (m_transfer.m_offset + m_transfer.m_length) / m_files.at(i).m_blockSize;
                trace.info(textLastBlock, m_transfer.m_lastBlock);
                m_transfer.m_lastBlock -= m_transfer.m_firstBlock;
                trace.info(textBlockCount, m_transfer.m_lastBlock + 1);
                m_transfer.m_block = m_transfer.m_firstBlock;
                return true;
            }
        }
    }
    return false;
}
