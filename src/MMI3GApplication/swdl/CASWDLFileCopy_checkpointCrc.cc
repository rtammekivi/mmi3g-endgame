/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN12CSwdlTextCrcC1Ei=0x086c4c4c _ZN12CSwdlTextCrcD1Ev=0x086c4c74 _ZN24CASWDLFileCopyCheckpointC1ERK9CHBStringS2_ixxjixiii=0x0864c628 _ZN24CASWDLFileCopyCheckpointC1Ev=0x0864c4ac _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CASWDLFileCopy.h"

CASWDLFileCopyCheckpoint::CASWDLFileCopyCheckpoint()
    : m_offset(0), m_bytesCopied(0), m_position(0), m_crc(0), m_checkedBytes(0), m_remaining(0), m_checksumIndex(0),
      m_metaInfoCrc(0), m_checkpointCrc(0), m_isPending(0)
{
}

int CASWDLFileCopy::checkpointCrc(const CSwdlString &source, const CSwdlString &target, int offset, long long bytesCopied,
                                  long long position, unsigned crc, int checkedBytes, long long remaining, int checksumIndex,
                                  int metaInfoCrc)
{
    CSwdlTextCrc sum(1);
    sum.update(source);
    sum.update(target);
    sum.update((unsigned)offset);
    sum.update(bytesCopied);
    sum.update(position);
    sum.update(crc);
    sum.update((unsigned)checkedBytes);
    sum.update(remaining);
    sum.update((unsigned)checksumIndex);
    sum.update((unsigned)metaInfoCrc);
    return sum.value();
}

CASWDLFileCopyCheckpoint::CASWDLFileCopyCheckpoint(const CHBString &source, const CHBString &target, int offset,
                                                   long long bytesCopied, long long position, unsigned crc, int checkedBytes,
                                                   long long remaining, int checksumIndex, int metaInfoCrc, int checkpointCrc)
    : m_source(source), m_target(target), m_offset(offset), m_bytesCopied(bytesCopied), m_position(position), m_crc(crc),
      m_checkedBytes(checkedBytes), m_remaining(remaining), m_checksumIndex(checksumIndex), m_metaInfoCrc(metaInfoCrc),
      m_checkpointCrc(checkpointCrc), m_isPending(1)
{
}
