/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _Z10hbListCopyI18CASWDLFileCopyInfoEvPT_PKS1_i=0x0863d4c8 _ZN18CASWDLFileCopyInfoC1Ev=0x08640b4c _ZN18CASWDLFileCopyInfoD1Ev=0x0861fbf0 _ZN7CHBListI18CASWDLFileCopyInfoE7squeezeEv=0x08644c4c _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#include "CASWDLFileCopyInfo.h"

template void CHBList<CASWDLFileCopyInfo>::squeeze();
