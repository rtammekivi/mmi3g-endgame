/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-expensive-optimizations */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
void nvma_cct_to_xy(float *px, float *py, float t) __asm__("FUN_08152cc0");
void nvma_cct_to_xy(float *px, float *py, float t)
{
    double a, b, c, d, y3, y2, y1, y0;
    if (!(t < 4000.0f)) {
        a = -3025846900.0;
        d = 0.24039;
        b = 2107037.9;
        c = 222.6347;
        y3 = 3.081758;
        y2 = -5.8733867;
        y1 = 3.75112997;
        y0 = -0.37001483;
    } else {
        a = -266123900.0;
        d = 0.17991;
        b = -234358.9;
        c = 877.6956;
        if (!(t < 2222.0f)) {
            y3 = -0.9549476;
            y2 = -1.37418593;
            y1 = 2.09137015;
            y0 = -0.16748867;
        } else {
            y3 = -1.1063814;
            y2 = -1.3481102;
            y1 = 2.18555832;
            y0 = -0.20219683;
        }
    }
    double r = 1.0 / t;
    double x = c * r + d;
    r = r / t;
    x = x + b * r;
    r = r / t;
    x = x + a * r;
    double x2 = x * x;
    double y = y1 * x + y0 + y2 * x2 + y3 * x2 * x;
    *px = x;
    *py = y;
}
