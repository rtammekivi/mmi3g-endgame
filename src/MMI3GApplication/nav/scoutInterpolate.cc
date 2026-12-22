/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
int interpolateLength(unsigned long first, unsigned long second, int weight) __asm__("FUN_0823d558");

int interpolateLength(unsigned long first, unsigned long second, int weight)
{
    int rest = 256 - weight;
    int low = rest * (unsigned short)first;
    int high = rest * (first >> 16);
    low += weight * (unsigned short)second;
    high += weight * (second >> 16);
    return (low >> 8) + (high << 8);
}
