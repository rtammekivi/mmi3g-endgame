/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBString.h"
#include "CHBList.h"

template CHBList<CHBString>::CHBList();
