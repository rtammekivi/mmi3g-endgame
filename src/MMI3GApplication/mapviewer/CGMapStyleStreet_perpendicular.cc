/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sqrtf=0x08049788 __fpscr_values=0x09a61230 */
#include "CGPathStepperLinear.h"
#include "CGMapDrawContext.h"

extern "C" float sqrtf(float value);

enum { MaximumDistance = 50000 };

static inline int isTooLong(int dx, int dy)
{
    return dy <= -MaximumDistance || dy >= MaximumDistance || dx >= MaximumDistance || dx <= -MaximumDistance;
}

void perpendicular(int dx, int dy, const CGFixedValue &distance, CGNamePoint &offset) __asm__("FUN_09269a68");
void perpendicular(int dx, int dy, const CGFixedValue &distance, CGNamePoint &offset)
{
    if (isTooLong(dx, dy)) {
        do {
            dy >>= 4;
            dx >>= 4;
        } while (isTooLong(dx, dy));
    }
    float x = dx;
    float y = dy;
    int length = (int)sqrtf(x * x + y * y);
    if (length) {
        float offsetX = distance.rounded() * y / length;
        float offsetY = -distance.rounded() * x / length;
        offsetX += offsetX > 0.0f ? 0.5 : -0.5;
        offsetY += offsetY > 0.0f ? 0.5 : -0.5;
        offset.m_x = (int)offsetX;
        offset.m_y = (int)offsetY;
    } else {
        offset.set(0, 0);
    }
}
