/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CISPosPath.h"

class CISPosPathPool;

extern CISPosTwid noTwid __asm__("d_09d2e5e0");
extern CISPosXY noXY __asm__("d_09d2e5d8");
extern CISPosPathPool pathPool __asm__("d_09d2e5d4");

void constructTwid(CISPosTwid *twid, int vid, int isReverse) __asm__("FUN_08ee22d8");
void constructXY(CISPosXY *position, float x, float y) __asm__("FUN_08ee939e");
void constructPathPool(CISPosPathPool *pool) __asm__("FUN_08eead78");
void staticInitPath() __asm__("FUN_08eead90");

void staticInitPath()
{
    constructTwid(&noTwid, 0, 1);
    constructXY(&noXY, 0.0f, 0.0f);
    constructPathPool(&pathPool);
}
