#include <stdlib.h>
#include "navlibs.h"

namespace Sensors {

int compareDesc(const void *a, const void *b) __asm__("FUN_080541a0");

int GpsNormalizer::median(int *a, int n)
{
    if (n <= 0 || a == 0)
        return 0;
    qsort(a, n, 4, compareDesc);
    if (n <= 6)
        return a[0];
    if (n <= 8)
        return a[1];
    if (n <= 10)
        return a[2];
    return a[3];
}

}
