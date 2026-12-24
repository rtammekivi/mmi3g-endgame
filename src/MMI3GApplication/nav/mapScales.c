/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _Sin=0x080490c0 */
double _Sin(double angle, int quadrant);

int readScales(int type, int y, double *horizontal, double *vertical) __asm__("FUN_093872dc");

int readScales(int type, int y, double *horizontal, double *vertical)
{
    int error = 0;
    if (!horizontal)
        return 1;
    if (!vertical)
        return 1;
    if (type == 2) {
        *vertical = 1.1111111111111112;
        *horizontal = y / 100000.0 * 0.017453292519943295;
        *horizontal = 1.1111111111111112 * _Sin(*horizontal, 1);
    } else if (type == 1) {
        *vertical = 0.1111111111111111;
        *horizontal = y / 1000000.0 * 0.017453292519943295;
        *horizontal = 0.1111111111111111 * _Sin(*horizontal, 1);
    } else if (type == 6) {
        *vertical = 0.011111111111111112;
        *horizontal = y / 10000000.0 * 0.017453292519943295;
        *horizontal = 0.011111111111111112 * _Sin(*horizontal, 1);
    } else if (type == 0) {
        *horizontal = 1.0;
        *vertical = 1.0;
    } else if (type == 3) {
        *horizontal = y / 10000000.0 * 1.5707963267948966;
        *horizontal = _Sin(*horizontal, 1) * 1.5432098765432098;
        *vertical = 1.0;
    } else if (type == 4) {
        *vertical = 0.308641975308642;
        *horizontal = y / 360000.0 * 0.017453292519943295;
        *horizontal = 0.308641975308642 * _Sin(*horizontal, 1);
    } else if (type == 5) {
        *vertical = 0.009313225746154785;
        *horizontal = y / 1073741824.0 * 1.5707963267948966;
        *horizontal = 0.009313225746154785 * _Sin(*horizontal, 1);
    } else {
        *horizontal = 1.0;
        *vertical = 1.0;
        error = 1;
    }
    return error;
}
