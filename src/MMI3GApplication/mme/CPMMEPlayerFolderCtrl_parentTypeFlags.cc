/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPMMEPlayerFolderCtrl.h"

unsigned long long CPMMEPlayerFolderCtrl::parentTypeFlags()
{
    unsigned long long flags = 0;
    if (m_responses->contentFilter() != 0) {
        int type = entryFromEnd(m_path, 1).type;
        switch (type) {
        case 7:
            flags = 1;
            break;
        case 8:
            flags = 2;
            break;
        case 9:
            flags = 4;
            break;
        default:
            flags = 0;
            break;
        }
    }
    return flags;
}
