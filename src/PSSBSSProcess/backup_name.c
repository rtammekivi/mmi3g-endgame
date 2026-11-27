/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

char *StarRec_PAL_strrchr(const char *s, int c) __asm__("FUN_080491d4");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");

void *backup_name(const char *src, char *dst, int max) __asm__("FUN_081e11e4");

void *backup_name(const char *src, char *dst, int max)
{
    char *p = StarRec_PAL_strrchr(src, '.');
    int n = p - src;

    if (p == 0)
        n = StarRec_PAL_strlen(src);
    if (n > max - 5)
        n = max - 5;
    StarRec_PAL_strncpy(dst, src, n);
    return StarRec_PAL_memcpy(dst + n, ".bak", 5);
}
