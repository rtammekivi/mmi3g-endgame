/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBString10m_emptyRepE=0x09a31390 d_09cf9518=0x09cf9518 */
#include "CHBTrace.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceUpdateAfterFolderSelection __asm__("d_09cf9518");
extern const char sEntry[] __asm__("s_09603088");
extern const char sUpdateAll[] __asm__("s_096030b8");
extern const char sSql[] __asm__("s_096030d8");
extern const char sView[] __asm__("s_096030e8");
extern const char sWhere1[] __asm__("s_0960311c");
extern const char sWhere2[] __asm__("s_09603128");
extern const char sWhere3[] __asm__("s_09602f34");
extern const char sWhere4[] __asm__("s_09602f7c");
extern const char sWhere6[] __asm__("s_09602f98");
extern const char sWhere7[] __asm__("s_0960301c");
extern const char sWhere11[] __asm__("s_09602f50");
extern const char sWhere14[] __asm__("s_09602fb4");
extern const char sWhere15[] __asm__("s_09602fe0");
extern const char sWhere17[] __asm__("s_09603038");
extern const char sUpdateWhere[] __asm__("s_09603164");

void CPMMEMediaRecorderDelete::updateAfterFolderSelection(const unsigned long long *entryID, const CPlaylistEntryList *path,
                                                          int selectAll, int selected)
{
    CHBTrace trace(&traceUpdateAfterFolderSelection);
    const int &isSelected = selected;
    trace.info(sEntry, *entryID, (selectAll || false) ? 1 : 0);
    m_1d8 = 0;
    m_1d4 = selectAll != 0 && isSelected != 0;
    CHBString sql;
    CHBString where;
    CHBString &s = sql;
    bool updateAll = m_viewMode == 1 && selectAll != 0;
    if (updateAll) {
        s.format(sUpdateAll, (isSelected || false) ? 1 : 0);
        if (trace.isEnabled(64))
            trace.debug(sSql, s.c_str());
        m_dms->execute(this, s, 0, 0, 1);
        m_listener->updateFolderEmpty(isSelected);
        return;
    }
    int depth = path->count;
    m_1bc = m_viewMode;
    if (selectAll != 0) {
        depth--;
        m_1bc = 1;
        for (int i = 1; i <= m_views.count(); i++) {
            if (m_viewMode == m_views.at(i).m_8) {
                m_1bc = m_views.at(i).viewId;
                break;
            }
        }
    }
    trace.info(sView, m_viewMode, m_1bc, depth);
    switch (m_1bc) {
    case 1:
        switch (*entryID) {
        case 2:
            where.format(sWhere1, 0);
            break;
        case 8:
            where.format(sWhere1, 2);
            break;
        case 9:
            where.format(sWhere1, 4);
            break;
        case 10:
            where.format(sWhere1, 0);
            break;
        default:
            where.format(sWhere1, 1);
            break;
        }
        break;
    case 2: {
        CHBString &w = where;
        w.format(sWhere2, (isSelected || false) ? 1 : 0, *entryID);
        break;
    }
    case 3:
        where.format(sWhere3, *entryID);
        break;
    case 4:
        where.format(sWhere4, *entryID);
        break;
    case 6:
        where.format(sWhere6, *entryID);
        break;
    case 7:
        where.format(sWhere7, *entryID);
        break;
    case 11:
        where.format(sWhere11, (*path)[depth - 1].id, *entryID);
        break;
    case 14:
        where.format(sWhere14, (*path)[depth - 1].id, *entryID);
        break;
    case 15:
        where.format(sWhere15, (*path)[depth - 2].id, (*path)[depth - 1].id, *entryID);
        break;
    case 17:
        where.format(sWhere17, (*path)[depth - 1].id, *entryID);
        break;
    default:
        m_listener->updateFolderEmpty(0);
        return;
    }
    s.format(sUpdateWhere, (isSelected || false) ? 1 : 0, where.c_str());
    if (trace.isEnabled(64))
        trace.debug(sSql, s.c_str());
    m_dms->execute(this, s, 0, 0, 1);
    getCounts();
}
