/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CASWDLFileCopyThread.h"

extern const CHBTraceInfo traceFileCopyThread __asm__("d_09ce3610");
extern const char sNewCheckpoint[] __asm__("s_095afd88");
extern const char sCheckpoint[] __asm__("s_095afda0");
extern const char sNewCheckpointCrc[] __asm__("s_095afdb8");
extern const char sCheckpointCrc[] __asm__("s_095afdd4");
extern const char sCouldNotReadCheckpoint[] __asm__("s_095afdf0");
extern const char sCouldNotReadCheckpointMetaCRC[] __asm__("s_095afe10");
extern const char sCouldNotReadCheckpointFileCRC[] __asm__("s_095afe40");
extern const char sSlash[] __asm__("s_095afd58");
extern const char sCheckpointSourceDoesnTExist[] __asm__("s_095afe70");
extern const char sCheckpointSourceIsTooSmall[] __asm__("s_095afe94");
extern const char sCheckpointTargetDoesnTExist[] __asm__("s_095afec0");
extern const char sCheckpointTargetIsTooSmall[] __asm__("s_095afee4");
extern const char sCheckpointIsNotConsistentForDirectIo[] __asm__("s_095aff10");
extern const char sReadCheckpoint[] __asm__("s_095aff44");
extern const char sNoCheckpointForFound[] __asm__("s_095aff80");

#define TRACE_ERROR(...)            \
    do {                            \
        trace.error(__VA_ARGS__);   \
    } while (0)

int CASWDLFileCopyThread::readCheckpoint()
{
    CHBTrace trace(&traceFileCopyThread);
    int found = 1;
    CAGetFFSDataTarget file;
    CSwdlString name = m_targetRoot + CSwdlString(sNewCheckpoint);
    if (!file.exists(name, 0)) {
        name = m_targetRoot + CSwdlString(sCheckpoint);
        if (!file.exists(name, 0)) {
            name = m_targetRoot + CSwdlString(sNewCheckpointCrc);
            if (!file.exists(name, 0)) {
                name = m_targetRoot + CSwdlString(sCheckpointCrc);
                if (!file.exists(name, 0))
                    found = 0;
            }
        }
    }
    if (found) {
        long long position = 0;
        int blocks = 0;
        int metaInfoCrc = 0;
        int fileCrc = 0;
        CSwdlString source;
        CSwdlString target;
        int offset = 0;
        long long bytesCopied = 0;
        int m84 = 0;
        long long m48 = 0;
        int m118 = 0;
        char rest[4];
        rest[0] = 0;
        if (!file.open(name, 0, 1) || !file.read(source) || !file.read(target) || !file.read(offset) || !file.read(bytesCopied)
            || !file.read(position) || !file.read(blocks) || !file.read(m84) || !file.read(m48) || !file.read(m118)
            || !file.read(metaInfoCrc) || !file.read(fileCrc) || file.read(rest[0]) || !file.close()) {
            TRACE_ERROR(sCouldNotReadCheckpoint, name.c_str());
            return 0;
        }
        if (metaInfoCrc != m_metaInfoCrc) {
            TRACE_ERROR(sCouldNotReadCheckpointMetaCRC, name.c_str(), metaInfoCrc, m_metaInfoCrc);
            return 0;
        }
        int crc = m_copy->checkpointCrc(source, target, offset, bytesCopied, position, blocks, m84, m48, m118, metaInfoCrc);
        if (crc != fileCrc) {
            TRACE_ERROR(sCouldNotReadCheckpointFileCRC, name.c_str(), crc, fileCrc);
            return 0;
        }
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        CSwdlString medium = container->mediumPath();
        source = medium + CSwdlString(sSlash) + source;
        source = withoutDoubleSlashes(source);
        CAGetFFSDataTarget data;
        bool sourceExists = data.exists(source, 0);
        if (!sourceExists || data.size(source) < offset) {
            if (!sourceExists)
                TRACE_ERROR(sCheckpointSourceDoesnTExist, source.c_str());
            else
                TRACE_ERROR(sCheckpointSourceIsTooSmall, source.c_str(), data.size(source), offset);
            return 0;
        }
        bool targetExists = data.exists(target, 0);
        if (!targetExists || data.size(target) < offset) {
            if (!targetExists)
                TRACE_ERROR(sCheckpointTargetDoesnTExist, target.c_str());
            else
                TRACE_ERROR(sCheckpointTargetIsTooSmall, target.c_str(), data.size(target), offset);
            return 0;
        }
        if (!isBlockAligned(source, target, offset)) {
            TRACE_ERROR(sCheckpointIsNotConsistentForDirectIo, source.c_str(), target.c_str(), offset);
            return 0;
        }
        m_source = withoutDoubleSlashes(source);
        m_copy->m_offset = offset;
        m_copy->m_bytesCopied = bytesCopied;
        m_copy->m_position = position;
        m_copy->m_checkedBytes = m84;
        m_copy->m_remaining = m48;
        m_copy->m_checksumIndex = m118;
        m_copy->m_crc.setValue(blocks);
        if (trace.isEnabled(64))
            trace.debug(sReadCheckpoint, name.c_str(), source.c_str(), target.c_str(), offset, bytesCopied, position, m84, m48, m118,
                        blocks, metaInfoCrc, fileCrc);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sNoCheckpointForFound, m_targetRoot.c_str());
    }
    return found;
}
