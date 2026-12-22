/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN15CBTServiceClassC1Ev=0x08f6d184 _ZN15CBTServiceClassD1Ev=0x08f6d1a0 _Z10hbListCopyI15CBTServiceClassEvPT_PKS1_i=0x08f6d948 _ZN7CHBListI15CBTServiceClassE6insertEiiPKS0_=0x08f81a60 */
#include "CHBList.h"

struct CBTServiceClass {
    CBTServiceClass();
    ~CBTServiceClass();
    int m_status;
    int m_id;
    bool m_available;
};

template void CHBList<CBTServiceClass>::insert(int index, int n, const CBTServiceClass *values);
