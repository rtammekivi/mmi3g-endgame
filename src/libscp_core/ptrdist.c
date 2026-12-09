#include "scp.h"

int sPtrDist(const char *a, const char *b) __asm__("FUN_000390c8");

int sPtrDist(const char *a, const char *b)
{
    int n = 0;

    if (a == NULL || b == NULL) {
        n = 0;
    } else if (b != NULL) {
        while (b != a) {
            n++;
            b++;
        }
    }
    return n;
}
