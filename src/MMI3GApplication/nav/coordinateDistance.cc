/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-builtin-abs */
/* asmtree-syms: abs=0x0804cdac __udivdi3_i4=0x0804c428 __udivsi3_i4=0x0804a33c __movstrSI12_i4=0x0804d180 __divdi3_i4=0x0804ab70 */
struct SScaledPosition {
    int m_x;
    int m_y;
    char m_kind;
    char m_level;
    unsigned short m_xScale;
};

int unitScale(int unit, int latitude, double *xScale, double *yScale) __asm__("FUN_08ca8a88");
int vectorLength(int dx, int dy) __asm__("FUN_08ca837c");
void projectPosition(const SScaledPosition *from, const SScaledPosition *to, int length, int offset, SScaledPosition *result) __asm__("FUN_08ca8230");
void projectValidPosition(const SScaledPosition *from, const SScaledPosition *to, int length, int offset, SScaledPosition *result) __asm__("FUN_08ca82d4");
SScaledPosition *updateScale(SScaledPosition *position) __asm__("FUN_08ca82f0");
void setPosition(SScaledPosition *position, int x, int y, char kind, char level) __asm__("FUN_08ca8340");
int arcTangent(unsigned adjacent, int opposite) __asm__("FUN_08ca8434");
int directionAngle(int dx, int dy, int *length) __asm__("FUN_08ca84a4");
void vectorDirection(int dx, int dy, int *length, int *angle) __asm__("FUN_08ca84fc");
int scaledDifference(int x1, unsigned scale1, int x2, unsigned scale2) __asm__("FUN_08ca8004");
int positionDistance(const SScaledPosition *from, const SScaledPosition *to) __asm__("FUN_08ca8144");
void positionVector(const SScaledPosition *from, const SScaledPosition *to, int *length, short *angle) __asm__("FUN_08ca8194");
int positionOnLine(int x, int y, int fromX, int fromY, int toX, int toY) __asm__("FUN_08ca9044");
extern "C" int abs(int value);
extern const short arcTangentTable[] __asm__("d_0981ba88");

int scaledDifference(int x1, unsigned scale1, int x2, unsigned scale2)
{
    int difference = x1 - x2;
    int scaled = 0;
    if (difference) {
        unsigned scale = scale1 + scale2;
        unsigned size = __builtin_abs(difference);
        unsigned result;
        if (size < 0x4000)
            result = (size * scale + (scale >> 1)) >> 16;
        else if (size < 0x10000)
            result = ((size >> 2) * scale + (scale >> 3)) >> 14;
        else if (size < 0x40000)
            result = ((size >> 4) * scale + (scale >> 5)) >> 12;
        else if (size < 0x100000)
            result = ((size >> 6) * scale + (scale >> 7)) >> 10;
        else if (size < 0x400000)
            result = ((size >> 8) * scale + (scale >> 9)) >> 8;
        else if (size < 0x1000000)
            result = ((size >> 10) * scale + (scale >> 11)) >> 6;
        else if (size < 0x4000000)
            result = ((size >> 12) * scale + (scale >> 13)) >> 4;
        else if (size < 0x10000000)
            result = ((size >> 14) * scale + (scale >> 15)) >> 2;
        else
            result = (size >> 16) * scale + (scale >> 17);
        if (!result)
            result = 1;
        if (difference < 0)
            scaled = -result;
        else
            scaled = result;
    }
    return scaled;
}

inline int isMissing(const SScaledPosition *first, const SScaledPosition *second)
{
    return !first | !second;
}

int positionDistance(const SScaledPosition *from, const SScaledPosition *to)
{
    if (!from)
        return 0;
    if (!to)
        return 0;
    int dx = scaledDifference(from->m_x, from->m_xScale, to->m_x, to->m_xScale);
    int dy = from->m_y - to->m_y;
    return vectorLength(dx, dy);
}

void positionVector(const SScaledPosition *from, const SScaledPosition *to, int *length, short *angle)
{
    if (!from)
        return;
    if (!to)
        return;
    int dx = scaledDifference(from->m_x, from->m_xScale, to->m_x, to->m_xScale);
    int dy = from->m_y - to->m_y;
    if (angle) {
        int direction;
        vectorDirection(dx, dy, length, &direction);
        direction = (direction + 127) / 256;
        if (direction >= 360)
            direction -= 360;
        *angle = direction;
    } else if (length) {
        *length = vectorLength(dx, dy);
    }
}

void projectPosition(const SScaledPosition *from, const SScaledPosition *to, int length, int offset, SScaledPosition *result)
{
    if (isMissing(result, from))
        return;
    if (!to)
        return;
    if (length <= 0) {
        *result = *from;
        return;
    }
    result->m_x = to->m_x + static_cast<long long>(from->m_x - to->m_x) * offset / length;
    result->m_y = to->m_y + static_cast<long long>(from->m_y - to->m_y) * offset / length;
    result->m_kind = to->m_kind;
    result->m_level = to->m_level;
    result->m_xScale = to->m_xScale;
}

void projectValidPosition(const SScaledPosition *from, const SScaledPosition *to, int length, int offset, SScaledPosition *result)
{
    if (!from)
        return;
    if (!to)
        return;
    if (result)
        projectPosition(from, to, length, offset, result);
}

SScaledPosition *updateScale(SScaledPosition *position)
{
    double xScale;
    double yScale;
    if (!position)
        return 0;
    if (unitScale(3, position->m_y, &xScale, &yScale))
        return 0;
    position->m_xScale = static_cast<int>(xScale * 32768.0);
    return position;
}

void setPosition(SScaledPosition *position, int x, int y, char kind, char level)
{
    if (position) {
        position->m_kind = kind;
        position->m_level = level;
        position->m_x = x;
        position->m_y = y;
        updateScale(position);
    }
}

int arcTangent(unsigned adjacent, int opposite)
{
    unsigned ratio;
    if (static_cast<short>(opposite) == opposite)
        ratio = static_cast<unsigned>(opposite << 16) / adjacent;
    else
        ratio = (static_cast<unsigned long long>(opposite) << 16) / adjacent;
    unsigned fraction = ratio & 255;
    unsigned index = ratio >> 8;
    if (!fraction)
        return arcTangentTable[index];
    return ((256 - fraction) * arcTangentTable[index] + fraction * arcTangentTable[index + 1] + 127) >> 8;
}

int directionAngle(int dx, int dy, int *length)
{
    if (length)
        *length = vectorLength(dx, dy);
    if (dy == dx)
        return 45 * 256;
    if (dy > dx)
        return 90 * 256 - arcTangent(dy, dx);
    return arcTangent(dx, dy);
}

void vectorDirection(int dx, int dy, int *length, int *angle)
{
    int distance;
    int direction;
    int octant = dy == 0;
    if (dy > 0)
        octant += 2;
    octant <<= 2;
    octant += dx == 0;
    if (dx > 0)
        octant += 2;
    switch (octant) {
    case 0:
        direction = 180 * 256 + directionAngle(-dx, -dy, &distance);
        break;
    case 1:
        direction = 270 * 256;
        distance = -dy;
        break;
    case 2:
        direction = 360 * 256 - directionAngle(dx, -dy, &distance);
        break;
    case 4:
        direction = 180 * 256;
        distance = -dx;
        break;
    case 5:
        direction = 0;
        distance = 0;
        break;
    case 6:
        direction = 0;
        distance = dx;
        break;
    case 8:
        direction = 180 * 256 - directionAngle(-dx, dy, &distance);
        break;
    case 9:
        direction = 90 * 256;
        distance = dy;
        break;
    case 10:
        direction = directionAngle(dx, dy, &distance);
        break;
    default:
        direction = 0;
        distance = 0;
        break;
    }
    if (length)
        *length = distance;
    if (angle)
        *angle = direction;
}

inline int isSamePoint(int x1, int y1, int x2, int y2)
{
    return (x1 == x2) & (y1 == y2);
}

int positionOnLine(int x, int y, int fromX, int fromY, int toX, int toY)
{
    if (isSamePoint(fromX, fromY, toX, toY))
        return 0;
    if (abs(fromX - toX) > abs(fromY - toY)) {
        int direction = fromX >= toX ? -1 : 1;
        if (direction * (x - toX) > 0)
            return 1;
        return direction * (x - fromX) < 0 ? -1 : 0;
    }
    int direction = fromY >= toY ? -1 : 1;
    if (direction * (y - toY) > 0)
        return 1;
    return direction * (y - fromY) < 0 ? -1 : 0;
}
