/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: __udivdi3_i4=0x0804c428 __udivsi3_i4=0x0804a33c */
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
extern const short arcTangentTable[] __asm__("d_0981ba88");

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
