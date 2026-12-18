/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _Znaj=0x080550c8 _ZdaPv=0x08055104 _Z10hbListCopyI9R08052824EvPT_PKS1_i=0x080527b4 _ZN7CHBListI9R08052824E7reserveEi=0x08052824 _Z10hbListCopyI9R08057c34EvPT_PKS1_i=0x08057bb8 _ZN7CHBListI9R08057c34E7reserveEi=0x08057c34 _ZN9R0805aa18C1Ev=0x0805a794 _ZN9R0805aa18D1Ev=0x0805a7c4 _Z10hbListCopyI9R0805aa18EvPT_PKS1_i=0x0805a99c _ZN7CHBListI9R0805aa18E7reserveEi=0x0805aa18 _ZN9R0806b844C1Ev=0x0806a840 _ZN9R0806b844D1Ev=0x0806a72c _Z10hbListCopyI9R0806b844EvPT_PKS1_i=0x0806b3c4 _ZN7CHBListI9R0806b844E7reserveEi=0x0806b844 _Z10hbListCopyI9R08046d5cEvPT_PKS1_i=0x08046bac _ZN7CHBListI9R08046d5cE7reserveEi=0x08046d5c */
#include "CHBList.h"


struct R08052824 { char m_d[12]; };
template void CHBList<R08052824>::reserve(int n);

struct R08057c34 { char m_d[28]; };
template void CHBList<R08057c34>::reserve(int n);

struct R0805aa18 {
    R0805aa18();
    ~R0805aa18();
    char m_d[24];
};
template void CHBList<R0805aa18>::reserve(int n);

struct R0806b844 {
    R0806b844();
    ~R0806b844();
    char m_d[16];
};
template void CHBList<R0806b844>::reserve(int n);

struct R08046d5c { short m[1]; };
template void CHBList<R08046d5c>::reserve(int n);
