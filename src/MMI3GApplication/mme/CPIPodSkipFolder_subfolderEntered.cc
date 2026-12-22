/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16SSkipFolderLevelC1Ev=0x087b5a34 _ZN16SSkipFolderLevelD1Ev=0x087b5a54 _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 */
#include "CHBTraceMacros.h"
#include "CPIPodSkipFolder.h"

extern const CHBTraceInfo traceSubfolderEntered __asm__("d_09cf9d68");
extern const char nameNotEnabled[] __asm__("s_0960df30");
extern const char nameEmpty[] __asm__("s_0960df3c");
extern const char nameNoObserver[] __asm__("s_0960df40");
extern const char msgAbort[] __asm__("s_0960df4c");
extern const char msgEnterFailed[] __asm__("s_0960df9c");
extern const char msgEntered[] __asm__("s_0960dfd4");
extern const char msgSubfolderEmpty[] __asm__("s_0960e020");
extern const char nameAll[] __asm__("s_0960e064");
extern const char msgIgnoringAll[] __asm__("s_0960e068");
extern const char msgReturnToParent[] __asm__("s_0960e0a4");
extern const char msgContainsFolders[] __asm__("s_0960e104");
extern const char msgContainsFiles[] __asm__("s_0960e15c");

enum { CONTENT_FOLDERS = 2 };

void CPIPodSkipFolder::onEnterSubfolder()
{
    CHBTrace trace(&traceSubfolderEntered);
    m_isEntering = 0;
    if (!m_enabled || m_status != STATUS_EXPLORING || !m_observer) {
        TRACE_WARNING(trace, msgAbort, !m_enabled ? nameNotEnabled : nameEmpty, !m_observer ? nameNoObserver : nameEmpty, m_status);
        return;
    }
    if (m_explorer->result()) {
        trace.error(msgEnterFailed, m_explorer->result());
        return;
    }
    if (startQueuedRequest())
        return;
    getLastPathName(m_explorer->path(), m_levels[m_levels.count() - 1].m_name);
    m_levels[m_levels.count() - 1].m_childCount = m_explorer->entryCount();
    m_levels[m_levels.count() - 1].m_entry.m_name = m_explorer->name();
    if (m_backward)
        m_levels[m_levels.count() - 1].m_currentChild = m_levels[m_levels.count() - 1].m_childCount;
    trace.info(msgEntered, m_explorer->name().c_str(), m_explorer->path().c_str(), m_explorer->entryCount());
    if (!m_explorer->entryCount()) {
        trace.info(msgSubfolderEmpty);
        enterNextChild();
    } else {
        if ((m_levels.last().m_name == CHBString(nameAll) && m_levels[m_levels.count() - 2].m_childCount > 1) != 0) {
            trace.error(msgIgnoringAll);
            m_levels.removeLast();
            CHBString name;
            getPathName(name);
            if (trace.isEnabled(64))
                trace.debug(msgReturnToParent, m_levels.count(), m_levels.last().m_childCount,
                            m_levels.last().m_nextChild, m_levels.last().m_currentChild, name.c_str());
            enterParent();
        } else if (m_explorer->contentType() == CONTENT_FOLDERS) {
            trace.info(msgContainsFolders);
            enterNextChild();
        } else {
            trace.info(msgContainsFiles);
            foundNextPlayableFolder();
        }
    }
}
