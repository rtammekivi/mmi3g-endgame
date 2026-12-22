/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceNoFilesFound __asm__("d_09cf8b50");
extern const CHBString emptyTitle __asm__("d_09a6b4c0");
extern const char msgNoMoreFolders[] __asm__("s_095f5cdc");
extern const char msgNoChildFolders[] __asm__("s_095f5d24");
extern const char msgReturnToParent[] __asm__("s_095f5d7c");
extern const char msgRequestChild[] __asm__("s_095f5dc8");
extern const char listFilter[] __asm__("s_095f50f0");

void CPIPodAutoplayStrategy::noFilesFoundInFolder()
{
    CHBTrace trace(&traceNoFilesFound);
    if (isAborted())
        return;
    bool returned = false;
    SAutoplayLevel level(m_levels.last());
    m_levels.removeLast();
    while (level.m_offset >= level.m_childCount) {
        if (trace.isEnabled(64))
            trace.debug(msgNoChildFolders, level.m_entry.m_title.c_str(), m_levels.count());
        returned = true;
        if (m_levels.count() == 0) {
            trace.info(msgNoMoreFolders);
            completedAutoplay(emptyTitle);
            break;
        }
        level = m_levels.last();
        m_levels.removeLast();
    }
    level.m_offset++;
    m_levels.append(level);
    if (returned) {
        CHBString path;
        getPath(path);
        if (trace.isEnabled(64))
            trace.debug(msgReturnToParent, m_levels.count(), level.m_childCount, path.c_str());
        m_explorer->enterFolder(&m_parentListener, m_session, path, 0);
    } else {
        if (trace.isEnabled(64))
            trace.debug(msgRequestChild, level.m_offset - 1, m_levels.count(), level.m_childCount,
                        level.m_entry.m_title.c_str());
        m_explorer->requestEntries(&m_entriesListener, m_session, level.m_offset, 1, listFilter);
    }
}
