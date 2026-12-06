/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN12TVListEntryAD1Ev=0x0907d524 _ZN12TVListEntryBD1Ev=0x0907d050 _ZN7CHBListI12TVListEntryAED1Ev=0x089b4310 _ZN7CHBListI12TVListEntryBED1Ev=0x089b4368 */
#include "CHBList.h"

struct TVListEntryA {
    int m_0[8];
    ~TVListEntryA();
};

struct TVListEntryB {
    int m_0[7];
    ~TVListEntryB();
};

template CHBList<TVListEntryA>::~CHBList();
template CHBList<TVListEntryB>::~CHBList();
