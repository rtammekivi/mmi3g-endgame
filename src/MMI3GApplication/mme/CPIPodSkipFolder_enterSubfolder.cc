/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16SSkipFolderLevelC1Ev=0x087b5a34 _ZN16SSkipFolderLevelD1Ev=0x087b5a54 _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 */
#include "CPIPodSkipFolder.h"

extern const CHBTraceInfo traceEnterSubfolder __asm__("d_09cf9d98");
extern const char msgCannotEnter[] __asm__("s_0960dc34");
extern const char nameArtists[] __asm__("s_0960dc84");
extern const char nameBackward[] __asm__("s_0960dc8c");
extern const char nameForward[] __asm__("s_0960dc98");
extern const char msgSkipAll[] __asm__("s_0960dca0");
extern const char msgEntering[] __asm__("s_0960dd28");
extern const char emptyName[] __asm__("s_0960dd7c");

void CPIPodSkipFolder::enterSubfolder(int index)
{
    CHBTrace trace(&traceEnterSubfolder);
    if (m_levels.count() <= 1) {
        if (trace.isEnabled(2))
            trace.critical(msgCannotEnter, index, m_levels.count());
        return;
    }
    int skipAll = 0;
    {
        const CHBString &category = m_levels[1].m_name;
        CHBString artists(nameArtists);
        if (artists == category && index == 1 && m_levels[m_levels.count() - 1].m_childCount > index)
            skipAll = 1;
    }
    if (skipAll) {
        trace.info(msgSkipAll, m_levels[m_levels.count() - 1].m_childCount, m_backward ? nameBackward : nameForward);
        m_levels[m_levels.count() - 1].m_currentChild = index - 1;
        enterNextChild();
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(msgEntering, index - 1, m_levels.count(), m_levels.last().m_childCount, m_levels.last().m_name.c_str());
    m_levels[m_levels.count() - 1].m_currentChild = index - 1;
    SSkipFolderLevel level;
    level.m_isKnown = 0;
    level.m_childCount = -1;
    level.m_offset = index - 1;
    level.m_name = emptyName;
    level.m_nextChild = 0;
    level.m_currentChild = -1;
    m_levels.append(level);
    m_isEntering = 1;
    m_explorer->enterSubfolder(m_listener, m_session, index, 1);
}
