/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CLwtGetPoiDetails.h"

unsigned currentPosition(int *segment, SLwtPosition *position, const char *caller) __asm__("FUN_08eabf20");

extern const char s_carPositionCaller[] __asm__("s_0991e7e8");

int CLwtGetPoiDetails::getCarPosition(SLwtPosition *position)
{
    int segment = 0;
    if (currentPosition(&segment, position, s_carPositionCaller) >> 1 & 1)
        return 1;
    *position = lwtNoPosition;
    return 0;
}
