/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CProfileManagerPresCtrl.h"

void CProfileManagerPresCtrl::finishProfilesDeleted()
{
    finalizeProfilesDeleted(m_downloadError);
}
