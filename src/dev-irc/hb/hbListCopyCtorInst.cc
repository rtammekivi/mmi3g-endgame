/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _Znaj=0x0806a498 _ZdaPv=0x0806a4d4 _Z10hbListCopyIsEvPT_PKS0_i=0x08047dac _ZN7CHBListIsEC1ERKS0_=0x08065248 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

template <> void hbListCopy<short>(short *dst, const short *src, int n);
template CHBList<short>::CHBList(const CHBList<short> &other);
