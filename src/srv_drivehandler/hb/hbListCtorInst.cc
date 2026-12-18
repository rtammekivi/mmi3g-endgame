/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _Znaj=0x080550c8 _ZN7CHBListI9E08044970EC1Ei=0x08044970 _ZN7CHBListI9E08052b8cEC1Ei=0x08052b8c _ZN7CHBListI9E0805c200EC1Ei=0x0805c200 */
#include "CHBList.h"

struct E08044970 { int m; };
template CHBList<E08044970>::CHBList(int capacity);

struct E08052b8c { int m; };
template CHBList<E08052b8c>::CHBList(int capacity);

struct E0805c200 { int m; };
template CHBList<E0805c200>::CHBList(int capacity);
