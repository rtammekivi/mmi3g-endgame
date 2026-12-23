/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "CGSceneryTileLists.h"
#include "CGPathStepperLinear.h"

CGFixedValue squareRoot(const CGFixedValue &value) __asm__("FUN_0924513c");
int isInTriangle(const CScreenPoint *triangle, const CScreenPoint &point) __asm__("FUN_0925935c");
int isOnLine(const CScreenPoint &from, const CScreenPoint &to, const CScreenPoint &point, int width) __asm__("FUN_09259530");

static inline int squaredDistance(const CScreenPoint &a, const CScreenPoint &b)
{
    int x = a.m_x - b.m_x;
    int y = a.m_y - b.m_y;
    return x * x + y * y;
}

int isOnLine(const CScreenPoint &from, const CScreenPoint &to, const CScreenPoint &point, int width)
{
    int squaredWidth = width * width;
    int x = point.m_x - from.m_x;
    int y = point.m_y - from.m_y;
    int isNear;
    if (x * x + y * y <= squaredWidth)
        isNear = 1;
    else
        isNear = squaredDistance(point, to) <= squaredWidth;
    if (!isNear) {
        x = from.m_x - to.m_x;
        y = from.m_y - to.m_y;
        int square = x * x + y * y;
        int shift = 0;
        while (square > 32766) {
            square >>= 2;
            shift++;
        }
        if (square >= 0) {
            CGFixedValue root = squareRoot(CGFixedValue(square));
            int length = root.rounded() << shift;
            if (length) {
                CScreenPoint offset(y * width / length, -(x * width) / length);
                CScreenPoint corners[4] = { from + offset, to + offset, from - offset, to - offset };
                isNear = isInTriangle(corners, point);
                if (!isNear)
                    isNear = isInTriangle(corners + 1, point);
            }
        }
    }
    return isNear;
}
