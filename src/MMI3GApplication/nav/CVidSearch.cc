/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN14CVidSearchBaseC2Ev=0x08210c84 _ZTV10CVidSearch=0x0941e0fc _ZN10CVidSearchC1ERK12SSearchPointiRKi=0x08210cc4 */
#include "CVidSearch.h"

enum { eNoDistance = 0x7fffffff };

CVidSearch::CVidSearch(const SSearchPoint &center, int radius, const int &name)
{
    m_area.m_center = center;
    setArea(center, radius);
    m_area.setName(name);
}

int CVidSearch::nearest(int *way, int *distance)
{
    int found = 0;
    int best = 0;
    *distance = eNoDistance;
    for (int result = first(&found); result == 1; result = next(&found)) {
        int current = m_area.distance(&found);
        if (current < *distance && m_name.isMatching(&found)) {
            *distance = current;
            best = found;
            if (current <= 0) {
                *way = best;
                return 1;
            }
        }
    }
    if (*distance != eNoDistance) {
        *way = best;
        return 1;
    }
    return 0;
}
