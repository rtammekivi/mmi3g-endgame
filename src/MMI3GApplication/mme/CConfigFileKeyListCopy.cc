/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI10CConfigKeyEC1ERKS1_=0x083ebeac _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZN9CHBStringC1ERKS_=0x08078b38 _Znaj=0x0807e760 _ZN10CConfigKeyC1Ev=0x083eb4b8 */
#include "CConfigFile.h"

template <> void hbListCopy(CConfigKey *to, const CConfigKey *from, int count) __asm__("FUN_083eba6c");

template CHBList<CConfigKey>::CHBList(const CHBList<CConfigKey> &other);
