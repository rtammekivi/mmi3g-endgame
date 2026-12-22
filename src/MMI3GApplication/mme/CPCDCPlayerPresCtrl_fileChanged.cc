/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CPlayPositionC1Ev=0x09182524 _ZN13CPlayPositionD1Ev=0x09182574 _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 */
#include "CPCDCPlayerPresCtrl.h"

enum { STATE_PLAYING = 1 };

extern const CHBTraceInfo traceFileChanged __asm__("d_09cf91b4");
extern const char msgTrackChanged[] __asm__("s_095fef90");
extern const char msgNoCachedFolder[] __asm__("s_095feff0");
extern const char emptyName[] __asm__("s_095fe4c8");

void CPCDCPlayerPresCtrl::onFileChanged(const long long &fid)
{
    CHBTrace trace(&traceFileChanged);
    CPlayPosition position;
    position.m_id = fid;
    position.m_time = m_timePos;
    CPFolderPath path;
    CHBString folder;
    CHBString file;
    int flags;
    m_state = STATE_PLAYING;
    m_stamp = m_model->playPosition().m_id;
    m_entryID = position.m_id;
    m_fileName = emptyName;
    m_startPosition = 0;
    if (m_sync.getCachedFolder(position, path, folder, file, flags)) {
        if (trace.isEnabled(64))
            trace.debug(msgTrackChanged, position.m_id, position.m_time, folder.c_str());
        CPFolderPath &current = m_model->m_folderPath;
        m_position = position;
        if (current.m_count <= 0
            || (path.m_count > 0 && current.last().m_id != ((const CPFolderPath &)path).last().m_id))
            setPlaybackFolderPath(path, file, 0, position.m_id, flags);
        else
            m_model->setPlayPosition(m_position);
    } else {
        trace.info(msgNoCachedFolder);
    }
}
