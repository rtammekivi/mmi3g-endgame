/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _Znaj=0x080550c8 _ZdaPv=0x08055104 _Z10hbListCopyI9R080472a8EvPT_PKS1_i=0x08047084 _ZN7CHBListI9R080472a8E7reserveEi=0x080472a8 _Z10hbListCopyI9R08049574EvPT_PKS1_i=0x080490b8 _ZN7CHBListI9R08049574E7reserveEi=0x08049574 _Z10hbListCopyI9R0804fa2cEvPT_PKS1_i=0x0804adac _ZN7CHBListI9R0804fa2cE7reserveEi=0x0804fa2c */
#include "CHBList.h"


struct R080472a8 { char m_d[4]; };
template void CHBList<R080472a8>::reserve(int n);

struct R08049574 { char m_d[4]; };
template void CHBList<R08049574>::reserve(int n);

struct R0804fa2c { char m_d[4]; };
template void CHBList<R0804fa2c>::reserve(int n);
