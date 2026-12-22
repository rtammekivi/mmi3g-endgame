/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 */
#include "CWhereAmI.h"
#include "navTrace.h"

struct SSearchRadii {
    int m_radius[6];
};

extern const SSearchRadii searchRadii __asm__("d_0941e500");
extern const char s_accessFailed[] __asm__("s_0941e518");
extern const char s_findNid[] __asm__("s_0941e544");

int clockTicks() __asm__("FUN_08e882c4");
int nodeAt(const SSearchPoint *position, int radius, int option, int *vid) __asm__("FUN_08ed9a70");

int CWhereAmI::findNid(const SSearchPoint *const position, int *const vid)
{
    *vid = 0;
    int nid = 0x3ffff;
    int start = clockTicks();
    SSearchRadii radii = searchRadii;
    unsigned count = 6;
    if (isOptionSet(0x800))
        count = 2;
    unsigned i;
    for (i = 0; i < count && !isValidId(nid); i++) {
        nid = nodeAt(position, radii.m_radius[i], 0, vid);
        if (!isLastAccessOk()) {
            navTrace(whereAmIInfo, s_accessFailed, i);
            break;
        }
    }
    int elapsed = clockTicks() - start;
    navTrace(whereAmIInfo, s_findNid, nid, *vid, i, elapsed);
    return nid;
}

