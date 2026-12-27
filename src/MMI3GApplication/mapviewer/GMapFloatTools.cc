/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 */

typedef unsigned short UInt16;

float getSine(short angle) __asm__("FUN_08cf94bc");
float getCosine(short angle) __asm__("FUN_08cf950c");
UInt16 getArcTangent(int x, int y) __asm__("FUN_08cf9568");
UInt16 getArcTangent(float x, float y) __asm__("FUN_08cf95e0");
UInt16 getAngle(int x, int y) __asm__("FUN_08cf965c");
UInt16 getAngle(float x, float y) __asm__("FUN_08cf9714");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_file[] __asm__("s_0982e2d0");
extern const float tangentTable[46] __asm__("d_0982dc74");
extern const float sineTable[360] __asm__("d_0982dd30");

enum { FullCircle = 360, TangentAmount = 46 };

float getSine(short angle)
{
    while (angle < 0)
        angle += FullCircle;
    return sineTable[static_cast<short>(angle % FullCircle)];
}

float getCosine(short angle)
{
    short index = angle;
    index %= FullCircle;
    index -= 270;
    while (index < 0)
        index += FullCircle;
    return sineTable[index];
}

UInt16 getArcTangent(int x, int y)
{
    if (!x) {
        hbAssertFailed(478, s_file);
        return 0;
    }
    float tangent = static_cast<float>(y) / static_cast<float>(x);
    int bounds[2];
    bounds[0] = 0;
    bounds[1] = TangentAmount;
    int middle = TangentAmount / 2;
    unsigned half;
    do {
        bounds[tangentTable[middle] > tangent] = middle;
        middle = bounds[0];
        half = static_cast<unsigned>(bounds[1] - middle) / 2;
        middle += half;
    } while (half);
    return middle;
}

UInt16 getArcTangent(float x, float y)
{
    if (x == 0.0f) {
        hbAssertFailed(514, s_file);
        return 0;
    }
    float tangent = y / x;
    int bounds[2];
    bounds[0] = 0;
    bounds[1] = TangentAmount;
    int middle = TangentAmount / 2;
    unsigned half;
    do {
        bounds[tangentTable[middle] > tangent] = middle;
        middle = bounds[0];
        half = static_cast<unsigned>(bounds[1] - middle) / 2;
        middle += half;
    } while (half);
    return middle;
}

UInt16 getAngle(int x, int y)
{
    if (x == 0) {
        if (y == 0)
            return 0;
        if (y > 0)
            return 90;
        return 270;
    }
    if (x >= 0) {
        if (y >= 0) {
            if (x >= y)
                return getArcTangent(x, y);
            return 90 - getArcTangent(y, x);
        }
        y = -y;
        if (x >= y)
            return 360 - getArcTangent(x, y);
        return 270 + getArcTangent(y, x);
    }
    if (y >= 0) {
        x = -x;
        if (x >= y)
            return 180 - getArcTangent(x, y);
        return 90 + getArcTangent(y, x);
    }
    x = -x;
    y = -y;
    if (x >= y)
        return 180 + getArcTangent(x, y);
    return 270 - getArcTangent(y, x);
}

UInt16 getAngle(float x, float y)
{
    if (x == 0.0f) {
        if (y == 0.0f)
            return 0;
        if (y > 0.0f)
            return 90;
        return 270;
    }
    if (x >= 0.0f) {
        if (y >= 0.0f) {
            if (x >= y)
                return getArcTangent(x, y);
            return 90 - getArcTangent(y, x);
        }
        y = -y;
        if (x >= y)
            return 360 - getArcTangent(x, y);
        return 270 + getArcTangent(y, x);
    }
    if (y >= 0.0f) {
        x = -x;
        if (x >= y)
            return 180 - getArcTangent(x, y);
        return 90 + getArcTangent(y, x);
    }
    x = -x;
    y = -y;
    if (x >= y)
        return 180 + getArcTangent(x, y);
    return 270 - getArcTangent(y, x);
}
