/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
#include "CGTmcData.h"

void CGTmcData::queueChanges(const CGTmcChangeList &changes)
{
    m_descriptions.append(changes);
    checkDirectoryQueue();
}
