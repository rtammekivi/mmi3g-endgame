/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CPIPodPlayerPresCtrl.h"

void CPIPodPlayerPresCtrl::findNextFolder(int previous)
{
    m_folderSearch.start(m_model->mediumID(), searchListener(), m_model->folderPath(), previous);
}
