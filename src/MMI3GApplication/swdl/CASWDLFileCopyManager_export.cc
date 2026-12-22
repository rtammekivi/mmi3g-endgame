/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlStringVectorD1Ev=0x0860caa4 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 */
#include "CASWDLFileCopyManager.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sText[] __asm__("s_095b0b6c");
extern const char s0[] __asm__("s_095b15f4");
extern const char sBackslash[] __asm__("s_095b0b70");
extern const char sDir[] __asm__("s_095b0b74");
extern const char sFile[] __asm__("s_095b0b78");
extern const char sText2[] __asm__("s_095b0b80");
extern const char sTODO[] __asm__("s_095b15f8");
extern const char sSemicolon[] __asm__("s_095b1600");
extern const char sNewline[] __asm__("s_095b1604");
extern const char sNO[] __asm__("s_095b1608");

static inline void appendEntryName(CSwdlString &entry, const CASWDLFileCopyInfo &info)
{
    entry << CSwdlString(sText) << CSwdlString(info.m_device) << CSwdlString(s0) << CSwdlString(info.m_module)
          << CSwdlString(sBackslash) << info.m_hardware << CSwdlString(sBackslash) << CSwdlString(info.m_14c)
          << CSwdlString(sBackslash) << CSwdlString(info.m_isDirectory ? sDir : sFile) << CSwdlString(sText2);
}

void CASWDLFileCopyManager::exportEntries(CSwdlStringVector &entries)
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CHBList<CHBString> exported;
    int i;
    for (i = 0; i < m_infos->count(); i++) {
        const CASWDLFileCopyInfo &info = (*const_cast<const CASWDLFileCopyInfoVector *>(m_infos))[i];
        if (container->phase() != 4 || container->failedDevices().count() == 0) {
            CSwdlString entry;
            appendEntryName(entry, info);
            if (info.m_1ac == 0) {
                exported.append(entry.toHBString());
                entry << CSwdlString(sTODO) << info.m_144 << CSwdlString(sSemicolon) << CSwdlString(info.m_18)
                      << CSwdlString(sSemicolon) << info.m_version << CSwdlString(sNewline);
                entries.append(entry);
            }
        }
    }
    for (i = 0; i < m_infos->count(); i++) {
        const CASWDLFileCopyInfo &info = (*const_cast<const CASWDLFileCopyInfoVector *>(m_infos))[i];
        if (container->phase() != 4 || container->failedDevices().count() == 0) {
            CSwdlString entry;
            appendEntryName(entry, info);
            if (info.m_1ac != 0 && info.m_144 != 0) {
                if (indexOf(exported, entry.toHBString()) == -1) {
                    exported.append(entry.toHBString());
                    entry << CSwdlString(sNO) << info.m_144 << CSwdlString(sSemicolon) << CSwdlString(info.m_14c)
                          << CSwdlString(sSemicolon) << info.m_144 << CSwdlString(sNewline);
                    entries.append(entry);
                }
            }
        }
    }
}
