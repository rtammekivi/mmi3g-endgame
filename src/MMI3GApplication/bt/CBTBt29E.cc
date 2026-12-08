/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListIiEC1ERKS0_=0x08839ca4 _Z10hbListCopyIiEvPT_PKS0_i=0x08839c54 */
#include "CHBList.h"

template CHBList<int>::CHBList(const CHBList &other);
