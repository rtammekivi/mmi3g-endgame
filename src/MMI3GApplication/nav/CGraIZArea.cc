/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: abs=0x0804cdac __movstrSI12_i4=0x0804d180 */
#include "CGraIZRouteExpander.h"
#include "rgTrace.h"

extern "C" int abs(int value);

extern STraceChannel traceGraArea __asm__("d_09d669f8");
extern const char s_area[] __asm__("s_099241e8");
extern const char s_file[] __asm__("s_09924218");

int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
void navAssertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

static inline int wrapCorner(int index)
{
    if (index == 4)
        index = 0;
    return index;
}

int CGraIZArea::contains(const SGraIZPosition *position) const
{
    int isInside = 0;
    if (m_isValid)
        isInside = contains(position->m_x, position->m_y);
    return isInside;
}
