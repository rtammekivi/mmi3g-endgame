/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __udivsi3_i4=0x0804a33c __ashldi3=0x08048cec .rodata=0x0980c320 */
#include "CGAtlasTasks.h"

enum { ContainerIdBits = 54, PixelShift = 5 };

unsigned long long CGAtlasGetSurfaceContainersInAreaTask::getContainerId(unsigned x, unsigned y,
                                                                         unsigned char level) const
{
    CGnTraceNull trace;
    unsigned size = static_cast<CGSurfaceModule *>(m_database->m_surface.m_object)->m_containerSize;
    unsigned column = x / size * size;
    unsigned row = y / size * size;
    unsigned long long id = ((unsigned long long)level << 54) | 0x4000000000000000ULL;
    column >>= PixelShift;
    row >>= PixelShift;
    for (unsigned char i = 0; i < ContainerIdBits; i++) {
        unsigned bit = 1 << (i >> 1);
        if ((i ^ 1) & 1) {
            if ((column & bit) == bit)
                id |= 1ULL << i;
        } else {
            if ((row & bit) == bit)
                id |= 1ULL << i;
        }
    }
    return id;
}
