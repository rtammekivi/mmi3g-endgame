/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN13CMmeTrackInfoC1Ev=0x083f077c _ZN13CMmeTrackInfoC1ERKS_=0x083f1060 _Z10hbListCopyI14CMmeTrackEntryEvPT_PKS1_i=0x083fba34 _ZN7CHBListI14CMmeTrackEntryEC1ERKS1_=0x084617e4 */
#include "CHBList.h"

struct CMmeTrackInfo {
    CMmeTrackInfo();
    CMmeTrackInfo(const CMmeTrackInfo &info);
    ~CMmeTrackInfo();

    char m_0[32];
};

struct CMmeTrackEntry {
    int m_index;
    CMmeTrackInfo m_info;
};

template CHBList<CMmeTrackEntry>::CHBList(const CHBList &other);
