/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPCDCPlayerPresCtrl.h"

extern const CHBTraceInfo traceFolderPath __asm__("d_09cf922c");
extern const char msgFolderPath[] __asm__("s_095fede0");
extern const char msgEmptyFolderPath[] __asm__("s_095fee34");
extern const char msgFolderPathEntry[] __asm__("s_095fee70");
extern const char msgSetBrowseFolder[] __asm__("s_095feed4");
extern const char emptyName[] __asm__("s_095fe4c8");

void CPCDCPlayerPresCtrl::setPlaybackFolderPath(CPFolderPath &path, const CHBString &name, const long long &,
                                                const long long &entryID, int flags)
{
    CHBTrace trace(&traceFolderPath);
    if (path.m_count > 0) {
        if (trace.isEnabled(64))
            trace.debug(msgFolderPath, path.last().m_name.c_str(), path.count(), name.c_str(), entryID);
    } else {
        trace.warning(msgEmptyFolderPath);
    }
    m_flags = flags;
    CHBString file(emptyName);
    for (int i = 0; i < path.m_count; i++) {
        long long id = path[i].m_id;
        file = path[i].m_name;
        if (trace.isEnabled(64))
            trace.debug(msgFolderPathEntry, id, file.c_str(), path[i].m_title.c_str(), path[i].contentType(),
                        path[i].length(), path[i].flags());
    }
    m_fileName = name;
    if (!m_model->isBrowseFolderValid() && path.m_count > 0) {
        trace.info(msgSetBrowseFolder, path.last().m_id, path.last().m_name.c_str());
        m_sync.setBrowseFolder(path);
    }
    m_model->setFolderPath(path);
    m_model->setPlayPosition(m_position);
}
