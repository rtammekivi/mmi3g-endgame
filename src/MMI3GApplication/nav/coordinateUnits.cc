/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

enum ECoordinateUnit {
    UnitNone,
    UnitMicroDegrees,
    UnitDegrees5,
    UnitGrid,
    UnitCentiSeconds,
    UnitCircle32,
    UnitDegrees7
};

#define MICRO_DEGREES 1e6
#define DEGREES_5 1e5
#define DEGREES_7 1e7
#define GRID_X 72000.0
#define GRID_Y (1e6 / 9)
#define CENTI_SECONDS 360000.0
#define CIRCLE_32 (4294967296.0 / 360)

void roundPoint(int *x, int *y, double exactX, double exactY) __asm__("FUN_08e80e5c");
void dividePoint(int x, int y, int divisor, int *resultX, int *resultY) __asm__("FUN_08e80ee0");
int convertDegrees7(int x, int y, unsigned unit, int *resultX, int *resultY) __asm__("FUN_08e80f1c");
int convertUnits(unsigned fromUnit, int x, int y, unsigned toUnit, int *resultX, int *resultY) __asm__("FUN_08e81000");

int convertDegrees7(int x, int y, unsigned unit, int *resultX, int *resultY)
{
    int result;
    switch (unit) {
    case UnitDegrees5:
        dividePoint(x, y, 100, resultX, resultY);
        return 0;
    case UnitMicroDegrees:
        dividePoint(x, y, 10, resultX, resultY);
        return 0;
    case UnitDegrees7:
        *resultX = x;
        *resultY = y;
        return 0;
    case UnitGrid:
        roundPoint(resultX, resultY, x * (CENTI_SECONDS / DEGREES_5 * 0.2 / 100), y * (GRID_Y / DEGREES_7));
        return 0;
    case UnitCentiSeconds:
        roundPoint(resultX, resultY, x * (CENTI_SECONDS / DEGREES_7), y * (CENTI_SECONDS / DEGREES_7));
        return 0;
    case UnitCircle32:
        roundPoint(resultX, resultY, x * (CIRCLE_32 / DEGREES_7), y * (CIRCLE_32 / DEGREES_7));
        return 0;
    case UnitNone:
        result = 1;
        break;
    }
    *resultX = 0;
    *resultY = 0;
    return result;
}

static inline int convertDegrees5(int x, int y, unsigned unit, int *resultX, int *resultY)
{
    int result;
    switch (unit) {
    case UnitDegrees5:
        *resultX = x;
        *resultY = y;
        return 0;
    case UnitMicroDegrees:
        *resultX = x * 10;
        *resultY = y * 10;
        return 0;
    case UnitDegrees7:
        *resultX = x * 100;
        *resultY = y * 100;
        return 0;
    case UnitGrid:
        roundPoint(resultX, resultY, x * (CENTI_SECONDS / DEGREES_5 * 0.2), y * (GRID_Y / DEGREES_5));
        return 0;
    case UnitCentiSeconds:
        roundPoint(resultX, resultY, x * (CENTI_SECONDS / DEGREES_5), y * (CENTI_SECONDS / DEGREES_5));
        return 0;
    case UnitCircle32:
        roundPoint(resultX, resultY, x * (CIRCLE_32 / DEGREES_5), y * (CIRCLE_32 / DEGREES_5));
        return 0;
    case UnitNone:
        result = 1;
        break;
    }
    *resultX = 0;
    *resultY = 0;
    return result;
}

static inline int convertMicroDegrees(int x, int y, unsigned unit, int *resultX, int *resultY)
{
    int result;
    switch (unit) {
    case UnitDegrees5:
        dividePoint(x, y, 10, resultX, resultY);
        return 0;
    case UnitMicroDegrees:
        *resultX = x;
        *resultY = y;
        return 0;
    case UnitDegrees7:
        *resultX = x * 10;
        *resultY = y * 10;
        return 0;
    case UnitGrid:
        roundPoint(resultX, resultY, x * (GRID_X / MICRO_DEGREES), y * (GRID_Y / MICRO_DEGREES));
        return 0;
    case UnitCentiSeconds:
        roundPoint(resultX, resultY, x * (CENTI_SECONDS / MICRO_DEGREES), y * (CENTI_SECONDS / MICRO_DEGREES));
        return 0;
    case UnitCircle32:
        roundPoint(resultX, resultY, x * (CIRCLE_32 / MICRO_DEGREES), y * (CIRCLE_32 / MICRO_DEGREES));
        return 0;
    case UnitNone:
        result = 1;
        break;
    }
    *resultX = 0;
    *resultY = 0;
    return result;
}

static inline int convertGrid(int x, int y, unsigned unit, int *resultX, int *resultY)
{
    int result;
    switch (unit) {
    case UnitDegrees5:
        roundPoint(resultX, resultY, x * (DEGREES_5 * (1 / GRID_X)), y * (DEGREES_5 / GRID_Y));
        return 0;
    case UnitMicroDegrees:
        roundPoint(resultX, resultY, x * (MICRO_DEGREES / GRID_X), y * (MICRO_DEGREES / GRID_Y));
        return 0;
    case UnitDegrees7:
        roundPoint(resultX, resultY, x * (DEGREES_7 / GRID_X), y * (DEGREES_7 / GRID_Y));
        return 0;
    case UnitGrid:
        *resultX = x;
        *resultY = y;
        return 0;
    case UnitCentiSeconds:
        roundPoint(resultX, resultY, x * (CENTI_SECONDS / GRID_X), y * (9 * (CENTI_SECONDS / MICRO_DEGREES)));
        return 0;
    case UnitCircle32:
        roundPoint(resultX, resultY, x * (CIRCLE_32 / GRID_X), y * (9 * (CENTI_SECONDS / MICRO_DEGREES) * (CIRCLE_32 / CENTI_SECONDS)));
        return 0;
    case UnitNone:
        result = 1;
        break;
    }
    *resultX = 0;
    *resultY = 0;
    return result;
}

static inline int convertCentiSeconds(int x, int y, unsigned unit, int *resultX, int *resultY)
{
    int result;
    switch (unit) {
    case UnitDegrees5:
        roundPoint(resultX, resultY, x * (DEGREES_5 / CENTI_SECONDS), y * (DEGREES_5 / CENTI_SECONDS));
        return 0;
    case UnitMicroDegrees:
        roundPoint(resultX, resultY, x * (MICRO_DEGREES / CENTI_SECONDS), y * (MICRO_DEGREES / CENTI_SECONDS));
        return 0;
    case UnitDegrees7:
        roundPoint(resultX, resultY, x * (DEGREES_7 / CENTI_SECONDS), y * (DEGREES_7 / CENTI_SECONDS));
        return 0;
    case UnitGrid:
        roundPoint(resultX, resultY, x * (GRID_X / CENTI_SECONDS), y * (1 / (9 * (CENTI_SECONDS / MICRO_DEGREES))));
        return 0;
    case UnitCentiSeconds:
        *resultX = x;
        *resultY = y;
        return 0;
    case UnitCircle32:
        roundPoint(resultX, resultY, x * (CIRCLE_32 / CENTI_SECONDS), y * (CIRCLE_32 / CENTI_SECONDS));
        return 0;
    case UnitNone:
        result = 1;
        break;
    }
    *resultX = 0;
    *resultY = 0;
    return result;
}

static inline int convertCircle32(int x, int y, unsigned unit, int *resultX, int *resultY)
{
    int result;
    switch (unit) {
    case UnitDegrees5:
        roundPoint(resultX, resultY, x * (DEGREES_5 / CIRCLE_32), y * (DEGREES_5 / CIRCLE_32));
        return 0;
    case UnitMicroDegrees:
        roundPoint(resultX, resultY, x * (MICRO_DEGREES / CIRCLE_32), y * (MICRO_DEGREES / CIRCLE_32));
        return 0;
    case UnitDegrees7:
        roundPoint(resultX, resultY, x * (DEGREES_7 / CIRCLE_32), y * (DEGREES_7 / CIRCLE_32));
        return 0;
    case UnitGrid:
        roundPoint(resultX, resultY, x * (GRID_X / CIRCLE_32), y * (GRID_Y / CIRCLE_32));
        return 0;
    case UnitCentiSeconds:
        roundPoint(resultX, resultY, x * (CENTI_SECONDS / CIRCLE_32), y * (CENTI_SECONDS / CIRCLE_32));
        return 0;
    case UnitCircle32:
        *resultX = x;
        *resultY = y;
        return 0;
    case UnitNone:
        result = 1;
        break;
    }
    *resultX = 0;
    *resultY = 0;
    return result;
}

int convertUnits(unsigned fromUnit, int x, int y, unsigned toUnit, int *resultX, int *resultY)
{
    int result = 1;
    if (!resultX)
        return result;
    if (!resultY)
        return result;
    if (fromUnit == toUnit) {
        *resultX = x;
        *resultY = y;
        return 0;
    }
    switch (fromUnit) {
    case UnitDegrees5:
        return convertDegrees5(x, y, toUnit, resultX, resultY);
    case UnitMicroDegrees:
        return convertMicroDegrees(x, y, toUnit, resultX, resultY);
    case UnitDegrees7:
        return convertDegrees7(x, y, toUnit, resultX, resultY);
    case UnitGrid:
        return convertGrid(x, y, toUnit, resultX, resultY);
    case UnitCentiSeconds:
        return convertCentiSeconds(x, y, toUnit, resultX, resultY);
    case UnitCircle32:
        return convertCircle32(x, y, toUnit, resultX, resultY);
    case UnitNone:
        result = 1;
        break;
    }
    *resultX = 0;
    *resultY = 0;
    return result;
}
