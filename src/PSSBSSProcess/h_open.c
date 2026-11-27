/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

int printf(const char *fmt, ...) __asm__("FUN_080469cc");

struct bt_ioh *h_open(const char *name, const char *mode) __asm__("FUN_081d81a8");

struct bt_ioh *h_open(const char *name, const char *mode)
{
    printf("h_open %s % s\n", name, mode);
    return h_alloc();
}
