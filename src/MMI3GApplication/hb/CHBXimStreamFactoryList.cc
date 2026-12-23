/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyIP15CHBBitmapStreamEvPT_PKS2_i=0x0806b864 _ZN7CHBListIP15CHBBitmapStreamE7squeezeEv=0x09243228 */
#include "CHBList.h"
#include "CHBXimStreams.h"

template void CHBList<CHBBitmapStream *>::squeeze();
