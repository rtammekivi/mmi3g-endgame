/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _Znaj=0x0806a498 _ZN7CHBListI9E080694e4EC1Ei=0x080694e4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E080694e4 { int m; };
template CHBList<E080694e4>::CHBList(int capacity);
