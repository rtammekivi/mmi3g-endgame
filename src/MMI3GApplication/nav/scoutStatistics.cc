/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
extern short scoutHits[2][8] __asm__("d_09c425e8");

void countScoutHit(bool backward, int level) __asm__("FUN_0823f488");

void countScoutHit(bool backward, int level)
{
    scoutHits[backward ? 1 : 0][level]++;
}
