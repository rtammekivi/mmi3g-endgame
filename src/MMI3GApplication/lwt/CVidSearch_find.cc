/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CVidSearch.h"

unsigned CVidSearch::find(const SSearchPoint &center, int radius, const char *name)
{
    unsigned way;
    int distance;
    m_area.set(center, name);
    setArea(center, radius);
    if (search(&way, &distance))
        return way;
    return 0;
}
