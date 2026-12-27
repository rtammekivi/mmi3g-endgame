/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZmiRK11CGMapVectorS1_=0x09275ddc _ZeqRK11CGMapVectorS1_=0x09275f04 _ZN7CHBListI11CGMapVectorEC1Ev=0x09275f3c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
#include "CGMapVector.h"

template CHBList<CGMapVector>::CHBList();

static inline float x(const CGMapVector &vector)
{
    return vector.m_x;
}

static inline float y(const CGMapVector &vector)
{
    return vector.m_y;
}

CGMapVector operator-(const CGMapVector &a, const CGMapVector &b)
{
    return CGMapVector(a.m_x - x(b), a.m_y - y(b));
}

int operator==(const CGMapVector &a, const CGMapVector &b)
{
    return a.m_x == x(b) && a.m_y == y(b);
}
