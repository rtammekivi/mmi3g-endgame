/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z16hbListLowerBoundIP11CG2DOverlay18CG2DOverlayCompareEiPKT_iRS4_T0_=0x0930a0e8 _Z16hbListLowerBoundI15CG25DGroupEntry17CG25DGroupCompareEiPKT_iRS3_T0_=0x0930b648 */
#include "CHBSortedList.h"

class CG2DOverlay;

struct CG2DOverlayCompare {
    int operator()(CG2DOverlay *const &a, CG2DOverlay *const &b) const { return a > b ? -1 : b > a ? 1 : 0; }
};

struct CG25DGroupEntry {
    unsigned m_key;
    int m_4[4];
};

struct CG25DGroupCompare {
    int operator()(const CG25DGroupEntry &a, const CG25DGroupEntry &b) const { return a.m_key > b.m_key ? -1 : b.m_key > a.m_key ? 1 : 0; }
};

template int hbListLowerBound(CG2DOverlay *const *values, int count, CG2DOverlay *const &value, CG2DOverlayCompare compare);
template int hbListLowerBound(const CG25DGroupEntry *values, int count, const CG25DGroupEntry &value, CG25DGroupCompare compare);
