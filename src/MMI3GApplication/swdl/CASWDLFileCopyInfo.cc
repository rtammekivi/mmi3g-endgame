/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyInfo.h"
#include "CASWDownloadCtrlDataContainer.h"

extern const CHBString finalizeTargetPrefix __asm__("d_09ce361c");

CHBString CASWDLFileCopyInfo::targetPath() const
{
    if (m_target.begin() == m_target.find(finalizeTargetPrefix))
        return (CASWDownloadCtrlDataContainer::instance()->finalizePath() + CSwdlString(m_target.mid(m_target.length() - finalizeTargetPrefix.length()))).toHBString();
    return m_target;
}

bool CASWDLFileCopyInfo::isFinalizeTarget() const
{
    return m_target.begin() == m_target.find(finalizeTargetPrefix);
}
