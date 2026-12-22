/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "CASWDLFileCopyInfo.h"

const CASWDLInstalledModuleVector &CASWDLFileCopyInfoContainer::modules() const
{
    const_cast<CASWDLFileCopyInfoContainer *>(this)->load();
    return m_modules;
}
