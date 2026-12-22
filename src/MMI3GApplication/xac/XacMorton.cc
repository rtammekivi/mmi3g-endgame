/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */

typedef unsigned UInt32;
typedef unsigned long long UInt64;

UInt64 getMortonCode(int x, int y) __asm__("FUN_08cf62c0");
void getMortonCoordinates(UInt64 code, int &x, int &y) __asm__("FUN_08cf6304");

UInt64 getMortonCode(int x, int y)
{
    UInt64 code = 0;
    UInt64 bit = 1;
    for (int mask = 1; mask; mask <<= 1) {
        if (x & mask)
            code |= bit;
        bit <<= 1;
        if (y & mask)
            code |= bit;
        bit <<= 1;
    }
    return code;
}

void getMortonCoordinates(UInt64 code, int &x, int &y)
{
    x = 0;
    y = 0;
    UInt64 bit = 1;
    for (int mask = 1; mask; mask <<= 1) {
        if (code & bit)
            x |= mask;
        bit <<= 1;
        if (code & bit)
            y |= mask;
        bit <<= 1;
    }
}
