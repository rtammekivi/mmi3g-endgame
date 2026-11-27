#include <stdlib.h>

void AoLog(int level, const char *fmt, ...);

int mpega_scansize(void)
{
    int size = 0x2000;
    char *e = getenv("MM_MP3_SCANSIZE");

    if (e) {
        size = (atoi(e) + 7) & ~3;
        if (size <= 0x7ff) {
            size = 0x800;
            AoLog(3, "getting a MM_MP3_SCANSIZE too small going with MINIMAL value of %dbytes", size);
        }
    }
    return size;
}
