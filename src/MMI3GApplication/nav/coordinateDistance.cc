/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: __udivdi3_i4=0x0804c428 __udivsi3_i4=0x0804a33c __movstrSI12_i4=0x0804d180 __divdi3_i4=0x0804ab70 */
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
int scaledDifference(int x1, unsigned short scale1, int x2, unsigned short scale2) __asm__("FUN_08ca8004");
void positionVector(const SScaledPosition *from, const SScaledPosition *to, int *length, short *angle) __asm__("FUN_08ca8194");
extern const short arcTangentTable[] __asm__("d_0981ba88");

inline int isMissing(const SScaledPosition *first, const SScaledPosition *second)
{
    return !first | !second;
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
