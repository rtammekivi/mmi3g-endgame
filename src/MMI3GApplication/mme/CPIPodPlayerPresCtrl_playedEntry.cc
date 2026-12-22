/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CPIPodPlayerPresCtrl.h"

extern const char sCurrentTrack[] __asm__("s_095f08e4");

enum { NO_ENTRY = 8888888 };

void CPIPodPlayerPresCtrl::getPlayedEntry(const CPlayerTrackPosition &position, unsigned long long &entryID)
{
    CPFolderPath &folderPath = m_playbackFolder;
    if (folderPath.m_count > 0) {
        int offset = 0;
        int folder;
        int index;
        m_iPod.playbackMapper().split(folderPath.last().m_id, offset, folder, index);
        if (position.m_index <= 0)
            offset = 0;
        else
            offset = position.m_index - 1;
        entryID = CPIPodFolderIDMapper::entryID(offset, index, sCurrentTrack);
    } else {
        entryID = NO_ENTRY;
    }
}
