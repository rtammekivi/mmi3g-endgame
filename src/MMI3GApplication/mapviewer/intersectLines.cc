/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */

int intersectLines(float &x, float &y, float &t, float x1, float y1, float dx1, float dy1, float x2, float y2, float dx2,
                   float dy2) __asm__("FUN_080c4ed4");

int intersectLines(float &x, float &y, float &t, float x1, float y1, float dx1, float dy1, float x2, float y2, float dx2,
                   float dy2)
{
    t = 0;
    double denominator = dy2 * dx1 - dx2 * dy1;
    double numerator = (x2 - x1) * dy1 - (y2 - y1) * dx1;
    if (denominator == 0) {
        if (numerator != 0)
            return 0;
        x = (x2 + x1) * 0.5f;
        y = (y2 + y1) * 0.5f;
        return 1;
    }
    numerator /= denominator;
    x = x2 + dx2 * numerator;
    y = y2 + dy2 * numerator;
    t = numerator;
    return 1;
}
