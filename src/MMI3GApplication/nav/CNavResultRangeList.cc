/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN7CHBListI11CNavResult1I9CNavRangeEE6removeEii=0x08db2d00 */
#include "CHBList.h"

struct CNavRange {
    int m_first;
    int m_last;
};

template <class First> struct CNavResult1 {
    First m_first;
    int m_reserved[3];
};

template void CHBList<CNavResult1<CNavRange> >::remove(int first, int last);
