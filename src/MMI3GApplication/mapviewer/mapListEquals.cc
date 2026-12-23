/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGMapNameManagerLists.h"

struct SGMapNameTarget {
    int operator==(const SGMapNameTarget &other) const __asm__("FUN_08d310bc");

    int m_0[8];
};

int hbListEquals(const SGMapNamePlace *left, const SGMapNamePlace *right, int count) __asm__("FUN_092839b4");
int hbListEquals(const SGMapNameTarget *left, const SGMapNameTarget *right, int count) __asm__("FUN_0928450c");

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

int hbListEquals(const SGMapNameTarget *left, const SGMapNameTarget *right, int count)
{
    int equal = left == right;
    if (!equal && areValid(left, right) && count >= 0) {
        equal = 1;
        while (count-- > 0 && equal)
            equal = left[count] == right[count] ? equal : 0;
    }
    return equal;
}
