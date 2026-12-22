/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-unit-at-a-time -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI13SGElementTextED1Ev=0x08c88144 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGHydraInterface.h"

template CHBList<SGElementText>::~CHBList();
