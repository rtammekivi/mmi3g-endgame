/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");

inline double cos(double angle)
{
    return _Sin(angle, 1);
}

int unitScale(int unit, int latitude, double *xScale, double *yScale) __asm__("FUN_08ca8a88");

int unitScale(int unit, int latitude, double *xScale, double *yScale)
{
    const double radians = 3.14159265358979323846 / 180;
    int result = 0;
    if (xScale == 0)
        return 1;
    if (yScale == 0)
        return 1;
    if (unit == 2) {
        *yScale = 1.1111111111111112;
        *xScale = latitude / 100000.0 * radians;
        *xScale = 1.1111111111111112 * cos(*xScale);
    } else if (unit == 1) {
        *yScale = 0.1111111111111111;
        *xScale = latitude / 1000000.0 * radians;
        *xScale = 0.1111111111111111 * cos(*xScale);
    } else if (unit == 3) {
        *xScale = latitude / 10000000.0 * 1.5707963267948966;
        *xScale = cos(*xScale) * (10000000.0 / 6480000.0);
        *yScale = 1.0;
    } else if (unit == 4) {
        *yScale = 0.308641975308642;
        *xScale = latitude / 360000.0 * radians;
        *xScale = 0.308641975308642 * cos(*xScale);
    } else if (unit == 5) {
        *yScale = 10000000.0 * 9.313225746154785e-10;
        *xScale = latitude * 9.313225746154785e-10 * 1.5707963267948966;
        *xScale = 10000000.0 * 9.313225746154785e-10 * cos(*xScale);
    } else {
        *xScale = 1.0;
        *yScale = 1.0;
        result = 1;
    }
    return result;
}
