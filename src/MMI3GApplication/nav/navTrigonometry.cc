/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 __sdivsi3_i4=0x08048e3c abs=0x0804cdac */

enum {
    AngleShift = 8,
    Angle45 = 45 << AngleShift,
    Angle90 = 90 << AngleShift,
    Angle180 = 180 << AngleShift,
    Angle270 = 270 << AngleShift,
    Angle360 = 360 << AngleShift
};

enum { Negative, Zero, Positive };

enum { DiagonalFactor = 92682 };

extern "C" int abs(int value);

extern const short g_arcTangents[] __asm__("d_09870dac");
extern const short g_sines[] __asm__("d_09870fae");

int xacDistance(int x, int y) __asm__("FUN_08e80968");
unsigned squareRoot(unsigned value) __asm__("FUN_09382ed8");
unsigned squareRoot64(unsigned long long value) __asm__("FUN_09382efc");
int arcTangent(int adjacent, int opposite) __asm__("FUN_08e80a38");
int getQuadrantAngle(int x, int y, int *distance) __asm__("FUN_08e80ab0");
void xacPolar(int x, int y, int *distance, int *angle) __asm__("FUN_08e80b14");
void getHeading(int x, int y, int *distance, short *heading) __asm__("FUN_08e80be4");
short getSine(short angle) __asm__("FUN_08e80c3c");
void getOffset(int distance, short heading, int *x, int *y) __asm__("FUN_08e80c9c");
short headingDifference(short left, short right) __asm__("FUN_08e80cf8");
short oppositeOf(short heading) __asm__("FUN_08e80d5c");
short addHeadings(short left, short right) __asm__("FUN_08e80d7e");
short getMeanHeading(short left, short right) __asm__("FUN_08e80db4");
int roundToInt(double value) __asm__("FUN_08e80e18");
void roundPoint(int *x, int *y, double exactX, double exactY) __asm__("FUN_08e80e5c");
int divideRounded(int value, int divisor) __asm__("FUN_08e80e98");

static inline bool fitsShort(int value) { return (short)value == value; }

static inline bool isSame(int left, int right)
{
    return left == right;
}

static inline int absolute(int value)
{
    int sign = value >> 31;
    value ^= sign;
    return value - sign;
}

int xacDistance(const int x, int y)
{
    int width = x;
    int height = y;
    width = absolute(width);
    y = absolute(height);
    if (fitsShort(width) && fitsShort(y)) {
        if (!isSame(y, width))
            return squareRoot(width * width + y * y);
        return (unsigned)(width * DiagonalFactor + 32767) >> 16;
    }
    long long square = width;
    square *= width;
    long long heightSquare = y;
    heightSquare *= y;
    return squareRoot64(square + heightSquare);
}

int arcTangent(int adjacent, int opposite)
{
    unsigned ratio;
    if (fitsShort(opposite))
        ratio = (unsigned)(opposite << 16) / (unsigned)adjacent;
    else
        ratio = ((unsigned long long)opposite << 16) / (unsigned)adjacent;
    unsigned fraction = ratio & 255;
    unsigned index = ratio >> 8;
    if (fraction == 0)
        return g_arcTangents[index];
    const short *entry = &g_arcTangents[index];
    int first = *entry++;
    return ((256 - fraction) * first + fraction * *entry + 127) >> 8;
}

int getQuadrantAngle(int x, int y, int *distance)
{
    if (distance)
        *distance = xacDistance(x, y);
    if (y == x)
        return Angle45;
    if (y > x)
        return Angle90 - arcTangent(y, x);
    return arcTangent(x, y);
}

void xacPolar(int x, int y, int *distance, int *angle)
{
    int length;
    int result;
    unsigned signs = y == 0;
    if (y > 0)
        signs += 2;
    signs <<= 2;
    signs += x == 0;
    if (x > 0)
        signs += 2;
    switch (signs) {
    case Negative * 4 + Negative:
        result = getQuadrantAngle(-x, -y, &length) + Angle180;
        break;
    case Negative * 4 + Zero:
        length = -y;
        result = Angle270;
        break;
    case Negative * 4 + Positive:
        result = Angle360 - getQuadrantAngle(x, -y, &length);
        break;
    case Zero * 4 + Negative:
        length = -x;
        result = Angle180;
        break;
    case Zero * 4 + Zero:
        result = 0;
        length = result;
        break;
    case Zero * 4 + Positive:
        result = 0;
        length = x;
        break;
    case Positive * 4 + Negative:
        result = Angle180 - getQuadrantAngle(-x, y, &length);
        break;
    case Positive * 4 + Zero:
        length = y;
        result = Angle90;
        break;
    case Positive * 4 + Positive:
        result = getQuadrantAngle(x, y, &length);
        break;
    default:
        result = 0;
        length = result;
        break;
    }
    if (distance)
        *distance = length;
    if (angle)
        *angle = result;
}

void getHeading(int x, int y, int *distance, short *heading)
{
    if (heading) {
        int angle;
        xacPolar(x, y, distance, &angle);
        angle = (angle + 127) / 256;
        if (angle > 359)
            angle -= 360;
        *heading = angle;
    } else {
        xacPolar(x, y, distance, 0);
    }
}

short getSine(short heading)
{
    int angle = heading;
    int isNegative = angle < 0;
    if (isNegative)
        angle = -angle;
    while (angle > 359)
        angle -= 360;
    if (angle > 179) {
        angle -= 180;
        isNegative = !isNegative;
    }
    if (angle > 90)
        angle = 180 - angle;
    int sine = g_sines[angle];
    if (isNegative)
        sine = -sine;
    return sine;
}

void getOffset(int distance, short heading, int *x, int *y)
{
    if (!x)
        return;
    if (!y)
        return;
    *x = getSine(heading + 90) * distance >> 8;
    *y = getSine(heading) * distance >> 8;
}

short headingDifference(short left, short right)
{
    short difference = left - right;
    if (difference > 180)
        return difference - 360;
    if (difference < -179)
        return difference + 360;
    return difference;
}

short oppositeOf(short heading)
{
    short opposite = heading - 180;
    if (opposite < 0)
        opposite += 360;
    return opposite;
}

short addHeadings(short left, short right)
{
    short sum = right + left;
    for (;;) {
        if (sum > 359) {
            sum -= 360;
            continue;
        }
        if (sum >= 0)
            return sum;
        sum += 360;
    }
}

short getMeanHeading(short left, short right)
{
    short mean = (left + right) / 2;
    if (abs(right - mean) > 90)
        return oppositeOf(mean);
    return mean;
}

int roundToInt(double value)
{
    if (!(value < 0))
        return (int)(value + 0.5);
    return -(int)(0.5 - value);
}

void roundPoint(int *x, int *y, double exactX, double exactY)
{
    *x = roundToInt(exactX);
    *y = roundToInt(exactY);
}

int divideRounded(int value, int divisor)
{
    if (value >= 0)
        return (value + divisor / 2) / divisor;
    return -((divisor / 2 - value) / divisor);
}
