/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPMediaSubCtrl.h"

void CPlaylist::clear()
{
    resize(0, CPlaylistEntry());
}

void CPlaylist::append(const CPlaylistEntry &entry)
{
    insert(m_count, 1, &entry);
}
