/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CPMMEFolderSelectsFake.h"

CPlaylistEntryList *CPMMEFolderSelectsFake::selectFolders(const int &mediaId)
{
    return (m_mediaId = mediaId) ? &m_folders : 0;
}
