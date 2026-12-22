/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CPMMEPlayerFolderCtrl.h"

extern const char sCachedFolderFormat[] __asm__("s_09610ecc");

int CPMMEPlayerFolderCtrl::getCachedFolder(const unsigned long long &entryID, CFolderPath &path, CHBString &folder,
                                           CHBString &file, int &flags)
{
    if (m_pendingState.m_path.count > 0) {
        if (m_playlistMode != 0) {
            return 0;
        }
        for (int i = 0; i < m_pendingState.m_entries.size(); i++) {
            CPlaylistEntry &entry = m_pendingState.m_entries[i];
            if (entryID == entry.id && (unsigned)(entry.type - 1) <= 1) {
                path = m_pendingState.m_path;
                folder.format(sCachedFolderFormat, m_pendingState.m_path.lastEntry().name.c_str());
                file = folderName(m_pendingState.m_path) + entry.name;
                flags = m_pendingState.m_flags;
                if (entryID == m_rowCache.m_currentID) {
                    return 1;
                }
                if (m_firstQuery != 0 || m_secondQuery != 0) {
                    stopQuery(&m_firstQuery);
                    stopQuery(&m_secondQuery);
                }
                return 1;
            }
        }
    }
    return 0;
}
