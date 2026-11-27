/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPMediaSubCtrl.h"

extern const char emptyText[] __asm__("s_0960c5ac");

void CLastMode::makeEmpty(const CMediumInfo &medium, const long long &id, const CHBString &name)
{
    long long zero = 0;
    CPlaylistEntry entry;
    entry.m_id = zero;
    entry.m_title = emptyText;
    entry.m_artist = emptyText;
    entry.m_type = 4;
    entry.m_20 = 0;
    m_playlist.clear();
    m_0 = medium.m_key;
    m_8 = id;
    m_playlist.append(entry);
    m_24 = 0;
    m_56 = emptyText;
    m_16 = 0;
    m_position = 0;
    m_48 = 0;
    m_dbl = 0;
    m_noPosition = 0;
    m_60 = name;
    m_44 = 0;
}
