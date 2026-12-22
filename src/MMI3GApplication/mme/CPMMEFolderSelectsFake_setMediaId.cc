/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CPMMEFolderSelectsFake.h"

int CPMMEFolderSelectsFake::setMediaId(const int &mediaId)
{
    m_folderCount = 0;
    m_mediaId = mediaId;
    selectGetAllFtypes();
    return 1;
}
