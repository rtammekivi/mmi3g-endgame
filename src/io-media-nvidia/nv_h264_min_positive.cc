/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gt_slice;

int gt_min_positive(gt_slice *s, int a, int b) __asm__("FUN_081e32c0");
int gt_min_positive(gt_slice *s, int a, int b)
{
    if ((a >= 0) & (b >= 0))
        return a > b ? b : a;
    return a >= b ? a : b;
}
