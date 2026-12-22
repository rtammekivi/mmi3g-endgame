/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 __movstrSI12_i4=0x0804d180 _Z10hbListCopyI15CTelCallRequestEvPT_PKS1_i=0x08990718 _ZN7CHBListI15CTelCallRequestEC1ERKS1_=0x08990788 */

#include "CHBList.h"

struct CTelCallRequest {
    int m_state;
    int m_id;
    int m_done;
};

template CHBList<CTelCallRequest>::CHBList(const CHBList<CTelCallRequest> &other);
