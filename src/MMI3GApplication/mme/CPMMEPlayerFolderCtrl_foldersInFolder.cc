/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceFoldersInFolder __asm__("d_09cfa144");
extern const char sSelectFoldersInFolder[] __asm__("s_09610398");
extern const char sNotFoldersInFolder[] __asm__("s_096103bc");

void CPMMEPlayerFolderCtrl::vcFoldersInFolder(CMediaResultSet *result)
{
    CHBTrace trace(&traceFoldersInFolder);
    if (m_foldersInFolderQuery == result && m_foldersInFolderQuery != 0) {
        trace.info(sSelectFoldersInFolder);
        int offset = m_counters.m_folderOffset;
        unsigned count = m_counters.m_folderCount;
        int rows = m_foldersInFolderQuery->rowCount();
        if (rows > 0) {
            count = rows >= (int)count ? 0 : count - rows;
            offset = 0;
        } else {
            offset = (long long)(unsigned)m_counters.m_trackCount >= offset ? 0 : offset - m_counters.m_trackCount;
        }
        if (count != 0) {
            requestFolders(offset, count);
        } else {
            foldersComplete(m_foldersInFolderQuery, m_queue.state());
        }
    } else {
        trace.error(sNotFoldersInFolder);
    }
}
