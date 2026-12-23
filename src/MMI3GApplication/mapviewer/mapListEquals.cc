/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#define CGMAPNAMECOLLECTION_LISTS
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"

int hbListEquals(const SGMapNamePlace *left, const SGMapNamePlace *right, int count) __asm__("FUN_092839b4");
int hbListEquals(const SGMapTargetPoi *left, const SGMapTargetPoi *right, int count) __asm__("FUN_0928450c");

static inline int areValid(const void *left, const void *right)
{
    int hasLeft = left != 0;
    int hasRight = right != 0;
    return hasLeft & hasRight;
}

int hbListEquals(const SGMapNamePlace *left, const SGMapNamePlace *right, int count)
{
    int equal = left == right;
    if (!equal && areValid(left, right) && count >= 0) {
        equal = 1;
        while (count-- > 0 && equal)
            if (!(left[count] == right[count]))
                equal = 0;
    }
    return equal;
}

int hbListEquals(const SGMapTargetPoi *left, const SGMapTargetPoi *right, int count)
{
    int equal = left == right;
    if (!equal && areValid(left, right) && count >= 0) {
        equal = 1;
        while (count-- > 0 && equal)
            equal = left[count] == right[count] ? equal : 0;
    }
    return equal;
}
