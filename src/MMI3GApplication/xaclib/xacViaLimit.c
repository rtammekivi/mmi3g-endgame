/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
extern const unsigned long long g_nearDistance __asm__("d_099297dc");
extern const unsigned long long g_middleDistance __asm__("d_099297e4");
extern const unsigned long long g_farDistance __asm__("d_099297ec");
extern const unsigned long long g_widestDistance __asm__("d_099297f4");

int xacDistanceX(const void *from, const void *to) __asm__("FUN_0827c670");
int xacDistanceY(const void *from, const void *to) __asm__("FUN_0827c450");
long long xacGetViaLimit(unsigned long long distance) __asm__("FUN_08f476ac");
long long xacSquareDistance(const void *from, const void *to) __asm__("FUN_08f4779c");

long long xacGetViaLimit(unsigned long long distance)
{
    long long limit;

    if (distance > g_nearDistance)
        limit = distance * 1129;
    else if (distance > g_middleDistance)
        limit = distance * 1239;
    else if (distance > g_farDistance)
        limit = distance * 1354;
    else if (distance > g_widestDistance)
        limit = distance * 1475;
    else
        limit = distance * 1600;
    return limit;
}

long long xacSquareDistance(const void *from, const void *to)
{
    int x = xacDistanceX(from, to);
    int y = xacDistanceY(from, to);
    return (long long)x * x + (long long)y * y;
}
