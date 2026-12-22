/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN24CASWDLFileCopyCheckpointC1ERK9CHBStringS2_ixxjixiii=0x0864c628 _ZN24CASWDLFileCopyCheckpointD1Ev=0x0864c4e4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopy.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSwdlDataTarget.h"

extern const char sCheckPointCrc[] __asm__("s_095b1a5c");
extern const char sCheckPoint[] __asm__("s_095b1a6c");
extern const char sSWDL[] __asm__("s_095b1a78");
extern const char sTxtZ[] __asm__("s_095b1a80");
extern const char sSWDL2[] __asm__("s_095b1a88");
extern const char sRenameToFailed[] __asm__("s_095b1a90");
extern const char sWritingCheckpointFailed[] __asm__("s_095b1aa8");
extern const char sWroteCheckpoint[] __asm__("s_095b1ac8");
extern const CHBTraceInfo copyTrace __asm__("d_09ce3660");

void CASWDLFileCopy::saveCheckpoint(int isCrc)
{
    CHBTrace trace(&copyTrace);
    CSwdlString medium = CASWDownloadCtrlDataContainer::instance()->mediumPath();
    CSwdlString source(m_source);
    source = source.substr(medium.length());
    int crc = checkpointCrc(source, CSwdlString(m_target), m_offset, m_bytesCopied, m_position, m_crc.value(), m_checkedBytes,
                            m_remaining, m_checksumIndex, m_metaInfoCrc);
    CASWDLFileCopyCheckpoint checkpoint(source.toHBString(), CHBString(m_target), m_offset, m_bytesCopied, m_position,
                                        m_crc.value(), m_checkedBytes, m_remaining, m_checksumIndex, m_metaInfoCrc, crc);
    if (isCrc)
        m_crcCheckpoint = checkpoint;
    else
        m_checkpoint = checkpoint;
}

int CASWDLFileCopy::writeCheckpoint(const CASWDLFileCopyCheckpoint &checkpoint, int isCrc)
{
    CHBTrace trace(&copyTrace);
    CSwdlString type(isCrc ? sCheckPointCrc : sCheckPoint);
    CSwdlString name = m_checkpointPath + CSwdlString(sSWDL) + type + CSwdlString(sTxtZ);
    CSwdlString oldName = m_checkpointPath + CSwdlString(sSWDL2) + type + CSwdlString(sTxtZ);
    CAWriteFFSDataTarget file;
    CAGetFFSDataTarget directory;
    int isRenamed = 0;
    if (directory.exists(name, 0)) {
        isRenamed = 1;
        file.remove(oldName);
        if (!file.rename(name, oldName)) {
            trace.error(sRenameToFailed, name.c_str(), oldName.c_str());
            return 0;
        }
    }
    int failed;
    if ((failed = (!file.open(name, 0) || !file.writeValue(CSwdlString(checkpoint.m_source)) ||
        !file.writeValue(CSwdlString(checkpoint.m_target)) || !file.writeValue(checkpoint.m_offset) ||
        !file.writeValue(checkpoint.m_bytesCopied) || !file.writeValue(checkpoint.m_position) ||
        !file.writeValue((int)checkpoint.m_crc) || !file.writeValue(checkpoint.m_checkedBytes) ||
        !file.writeValue(checkpoint.m_remaining) || !file.writeValue(checkpoint.m_checksumIndex) ||
        !file.writeValue(checkpoint.m_metaInfoCrc) || !file.writeValue(checkpoint.m_checkpointCrc) || !file.close()))) {
        trace.error(sWritingCheckpointFailed, name.c_str());
        return 0;
    }
    if (trace.isEnabled(64))
        trace.debug(sWroteCheckpoint, name.c_str(), checkpoint.m_source.c_str(), checkpoint.m_offset, checkpoint.m_bytesCopied,
                    checkpoint.m_checkedBytes, checkpoint.m_remaining, checkpoint.m_checksumIndex, checkpoint.m_crc,
                    checkpoint.m_metaInfoCrc, checkpoint.m_checkpointCrc);
    if (isRenamed)
        file.remove(oldName);
    return 1;
}
