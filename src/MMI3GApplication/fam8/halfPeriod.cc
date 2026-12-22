/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

int period() __asm__("FUN_0855632c");
int halfPeriod() __asm__("FUN_08556340");

static inline int isNegative(int value)
{
    return (unsigned)(value >> 31) >> 31;
}

int halfPeriod()
{
    int full = period();
    return (isNegative(full) + full) >> 1;
}
