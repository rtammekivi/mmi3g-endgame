/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
extern short scoutLevelLengths[][8] __asm__("d_09c425e8");

void getLevelLength(int reverse, int level, int *length, int *start) __asm__("FUN_0823d608");

void getLevelLength(int reverse, int level, int *length, int *start)
{
    *length = scoutLevelLengths[reverse ? 1 : 0][level];
    *start = 0;
    for (int i = 0; i < level; i++)
        *start += scoutLevelLengths[reverse ? 1 : 0][i];
}
