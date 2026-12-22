/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CLastModeD1Ev=0x087914fc _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPDVDPlayerPresCtrl.h"

enum { STATE_ACTIVATING = 2, CONTENT_TYPE_FOLDER = 4 };

extern const CHBTraceInfo traceSetActiveMedia __asm__("d_09cf8de4");
extern const char rootName[] __asm__("s_095f8400");

void getMediumQuery(unsigned mediumID, CHBString &query) __asm__("FUN_087c2ce0");

void CPDVDPlayerPresCtrl::requestSetActiveMedia(const CMediumInfo &medium, const CLastMode &lastMode, int)
{
    CHBTrace trace(&traceSetActiveMedia);
    CLastMode mode(lastMode);
    m_model->vf5(0);
    m_player->setRepeat(0);
    m_player->setRandom(0);
    m_playmode = 0;
    m_state = STATE_ACTIVATING;
    m_stamp = m_model->playPosition().m_id;
    m_readyEntryID = mode.m_24;
    m_timePos = mode.m_16;
    m_startPosition = mode.m_position;
    m_7ac = 0;
    CHBString query;
    getMediumQuery(medium.m_id, query);
    m_tracksessions->changeActiveMedia(medium.m_id, mode.m_position, query);
    m_folderCache.setActive(1);
    m_folderCache.setLastMode(mode);
    CPFolderPath path;
    CPlaylistEntry root;
    root.m_type = CONTENT_TYPE_FOLDER;
    root.m_id = 0;
    root.m_title = rootName;
    root.m_24 = 0;
    root.m_20 = 0;
    root.m_artist = root.m_title;
    path.append((const CPFolderPathEntry &)root);
    m_model->setFolderPath(path);
}
