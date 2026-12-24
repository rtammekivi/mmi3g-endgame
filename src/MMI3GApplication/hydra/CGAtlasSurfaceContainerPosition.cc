/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __ashldi3=0x08048cec .rodata=0x0980c3e0 */
#include "CGAtlasTasks.h"

enum { ContainerIdBits = 54, LevelShift = 54, PixelShift = 5 };

void CGAtlasGetSurfaceContainersInAreaTask::getContainerPosition(unsigned long long container, unsigned &x,
                                                                 unsigned &y, unsigned char &level) const
{
    CGnTraceNull trace;
    level = (container & 0x07c0000000000000ULL) >> LevelShift;
    x = 0;
    y = 0;
    unsigned columnBit = 1;
    unsigned rowBit = 1;
    for (unsigned char i = 0; i < ContainerIdBits; i++) {
        unsigned long long bit = 1ULL << i;
        if ((i ^ 1) & 1) {
            if ((container & bit) == bit)
                x |= columnBit;
            columnBit <<= 1;
        } else {
            if ((container & bit) == bit)
                y |= rowBit;
            rowBit <<= 1;
        }
    }
    x <<= PixelShift;
    y <<= PixelShift;
}
