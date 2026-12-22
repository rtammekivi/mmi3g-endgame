/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 */
#include "CASWDLFileCopyManager.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sBackslash[] __asm__("s_095b0b70");

void CASWDLFileCopyManager::setAllCheckModes(int mode)
{
    if (!m_infos)
        hbAssertFailed(1074, sSourceFile);
    CHBList<CHBString> modules;
    CASWDLFileCopyInfoVector &infos = *m_infos;
    for (int i = 0; i < infos.count(); i++) {
        CASWDLFileCopyInfo &info = infos[i];
        if (mode != 0) {
            if (info.m_1ac == 0)
                info.m_1ac = 1;
        } else {
            if (info.m_1ac != 1)
                info.m_1ac = 1;
            if (isInMetaInfo(info)) {
                if (info.m_13c != 0) {
                info.m_1ac = 0;
                CSwdlString name(info.m_device);
                name << CSwdlString(sBackslash) << CSwdlString(info.m_module);
                if (indexOf(modules, name.toHBString()) != -1)
                    hbAssertFailed(1098, sSourceFile);
                modules.append(name.toHBString());
                }
            } else {
                info.m_1ac = 3;
            }
        }
    }
}
