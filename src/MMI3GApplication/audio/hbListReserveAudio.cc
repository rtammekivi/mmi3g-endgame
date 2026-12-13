/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9R09067128C1Ev=0x0855e078 _Z10hbListCopyI9R09067128EvPT_PKS1_i=0x0855e308 _ZN7CHBListI9R09067128E7reserveEi=0x09067128 _ZN9R09068660C1Ev=0x09052bf4 _Z10hbListCopyI9R09068660EvPT_PKS1_i=0x090583fc _ZN7CHBListI9R09068660E7reserveEi=0x09068660 _ZN9R091a91f8C1Ev=0x0907b086 _Z10hbListCopyI9R091a91f8EvPT_PKS1_i=0x08834384 _ZN7CHBListI9R091a91f8E7reserveEi=0x091a91f8 */
#include "CHBList.h"

struct R09067128 {
    R09067128();
    char m_d[16];
};
template void CHBList<R09067128>::reserve(int n);

struct R09068660 {
    R09068660();
    char m_d[16];
};
template void CHBList<R09068660>::reserve(int n);

struct R091a91f8 {
    R091a91f8();
    char m_d[8];
};
template void CHBList<R091a91f8>::reserve(int n);
