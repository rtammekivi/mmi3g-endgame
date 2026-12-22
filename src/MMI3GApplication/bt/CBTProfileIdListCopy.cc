/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN12CBTProfileIdC1Ev=0x08f6d364 _ZN12CBTProfileIdC1ERKS_=0x08f6d382 _Z10hbListCopyI12CBTProfileIdEvPT_PKS1_i=0x084805fc _ZN7CHBListI12CBTProfileIdEC1ERKS1_=0x08489690 */
#include "CHBList.h"

struct CBTProfileId {
    CBTProfileId();
    CBTProfileId(const CBTProfileId &other);
    ~CBTProfileId();
    unsigned short m_uuid;
    char m_major;
    char m_minor;
};

template <> void hbListCopy<CBTProfileId>(CBTProfileId *dst, const CBTProfileId *src, int n);

template CHBList<CBTProfileId>::CHBList(const CHBList &other);
