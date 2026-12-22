/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16SSkipFolderLevelC1Ev=0x087b5a34 _ZN16SSkipFolderLevelD1Ev=0x087b5a54 _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 */
#include "CPIPodSkipFolder.h"

void CPIPodSkipFolder::fillLevels(CPFolderPath &path, CSkipFolderLevels &levels, int backward)
{
    levels.clear();
    SSkipFolderLevel level;
    for (int i = 0; i < path.count() - 1; i++) {
        const CPFolderPathEntry &entry = path[i];
        level.m_isKnown = 1;
        level.m_childCount = -1;
        level.m_offset = getEntryOffset(entry.m_id);
        level.m_entry = entry;
        level.m_name = entry.m_title;
        level.m_currentChild = getEntryOffset(path[i + 1].m_id);
        if (backward)
            level.m_nextChild = level.m_currentChild - 1;
        else
            level.m_nextChild = level.m_currentChild + 1;
        levels.append(level);
    }
}
