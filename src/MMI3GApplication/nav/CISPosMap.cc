/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CISPosXYC1Eff=0x08ee939e __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 */
#include "CISPos.h"

extern const CISPosGeo noPosition __asm__("d_0943586c");

float absolute(float value) __asm__("FUN_08049f68");
int toDegrees(const CISPosGeo &position, int *x, int *y) __asm__("FUN_0827cc28");
int fromDegrees(int x, int y, CISPosGeo *position) __asm__("FUN_0827cc58");

float toHeading(float angle)
{
    float heading = 90.0f - angle;
    if (heading < 0.0f)
        heading += 360.0f;
    return heading;
}

float angleDifference(float left, float right)
{
    float difference = absolute(right - left);
    if (difference > 180.0f)
        difference = 360.0f - difference;
    return difference;
}

CISPosGeo fromMap(const CISPosXY &position)
{
    CISPosGeo result = noPosition;
    int y = static_cast<int>(position.getY() * 100000.0f);
    int x = static_cast<int>(position.getX() * 100000.0f);
    fromDegrees(y, x, &result);
    return result;
}

CISPosXY toMap(const CISPosGeo &position)
{
    int x;
    int y;
    toDegrees(position, &x, &y);
    return CISPosXY(x * 0.00001f, y * 0.00001f);
}
