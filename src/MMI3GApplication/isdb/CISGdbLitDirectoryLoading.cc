/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN14CBlockIteratorC1EPKvj=0x080b625e */
#include "CBlockIterator.h"
#include "CISGdbLitDirectory.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceOnLoaded __asm__("d_098279d0");
extern const char s_jobMOkMInitFrom[] __asm__("s_098276c4");
extern const char s_noMessage[] __asm__("s_098276dc");
extern const char s_false[] __asm__("s_098276e0");

unsigned long long CISGdbLitBlockEntry::getOffset() const
{
    return m_offset | (unsigned long long)m_offsetHigh << 32;
}

void CISGdbLitDirectory::onLoaded(CHeapJobBase *job)
{
    CGnTraceScope trace(&traceOnLoaded);
    if (!(job->m_error && m_packedEntries))
        GN_ASSERT(&traceOnLoaded, GnError, 99, s_jobMOkMInitFrom, (s_noMessage));
    if (job->m_error && m_packedEntries) {
        CBlockIterator iterator((const void *)m_packedEntries, 0);
        int remainingSize = m_entrySize - m_skippedSize - m_offsetFormat - m_compressedSizeFormat - m_sizeFormat - m_flagsFormat;
        for (int block = 0; block < m_numberOfLitBlocks; block++) {
            iterator.advance(m_skippedSize);
            m_litBlocks[block].m_offsetHigh = 0;
            switch (m_offsetFormat) {
            case 1:
                m_litBlocks[block].m_offset = iterator.readUInt8();
                break;
            case 2:
                m_litBlocks[block].m_offset = iterator.readUInt16();
                break;
            case 3:
                m_litBlocks[block].m_offset = iterator.readUInt24();
                break;
            case 4:
                m_litBlocks[block].m_offset = iterator.readUInt32();
                break;
            case 5:
                m_litBlocks[block].m_offsetHigh = iterator.readUInt8();
                m_litBlocks[block].m_offset = iterator.readUInt32();
                break;
            case 6:
                m_litBlocks[block].m_offsetHigh = iterator.readUInt16();
                m_litBlocks[block].m_offset = iterator.readUInt32();
                break;
            default:
                GN_ASSERT(&traceOnLoaded, GnError, 127, s_false, (s_noMessage));
                m_litBlocks[block].m_offset = 0;
                break;
            }
            m_litBlocks[block].m_compressedSizeHigh = 0;
            switch (m_compressedSizeFormat) {
            case 1:
                m_litBlocks[block].m_compressedSize = iterator.readUInt8();
                break;
            case 2:
                m_litBlocks[block].m_compressedSize = iterator.readUInt16();
                break;
            case 3:
                m_litBlocks[block].m_compressedSizeHigh = iterator.readUInt8();
                m_litBlocks[block].m_compressedSize = iterator.readUInt16();
                break;
            case 4:
                m_litBlocks[block].m_compressedSizeHigh = iterator.readUInt16();
                m_litBlocks[block].m_compressedSize = iterator.readUInt16();
                break;
            default:
                GN_ASSERT(&traceOnLoaded, GnError, 140, s_false, (s_noMessage));
                m_litBlocks[block].m_compressedSize = 0;
                break;
            }
            m_litBlocks[block].m_sizeHigh = 0;
            switch (m_sizeFormat) {
            case 0:
                m_litBlocks[block].m_size = m_litBlocks[block].m_compressedSize;
                m_litBlocks[block].m_sizeHigh = m_litBlocks[block].m_compressedSizeHigh;
                break;
            case 1:
                m_litBlocks[block].m_size = iterator.readUInt8();
                break;
            case 2:
                m_litBlocks[block].m_size = iterator.readUInt16();
                break;
            case 3:
                m_litBlocks[block].m_sizeHigh = iterator.readUInt8();
                m_litBlocks[block].m_size = iterator.readUInt16();
                break;
            case 4:
                m_litBlocks[block].m_sizeHigh = iterator.readUInt16();
                m_litBlocks[block].m_size = iterator.readUInt16();
                break;
            default:
                GN_ASSERT(&traceOnLoaded, GnError, 155, s_false, (s_noMessage));
                m_litBlocks[block].m_compressedSize = 0;
                break;
            }
            m_litBlocks[block].m_flags = 0;
            switch (m_flagsFormat) {
            case 0:
                m_litBlocks[block].m_flags = 0;
                break;
            case 1:
                m_litBlocks[block].m_flags = iterator.readUInt8();
                break;
            default:
                GN_ASSERT(&traceOnLoaded, GnError, 164, s_false, (s_noMessage));
                break;
            }
            iterator.advance(remainingSize);
        }
        m_packedEntries = 0;
    }
}
