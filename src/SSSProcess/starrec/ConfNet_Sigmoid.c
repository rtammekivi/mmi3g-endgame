/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int ConfNet_Sigmoid(int x) __asm__("FUN_0810c9e0");

int ConfNet_Sigmoid(int x)
{
    int neg = x < 0;
    int step;
    int idx;
    int res;

    if (neg)
        x = -x;
    {
        int a[20] = {
            0x1f68, 0x1bd6, 0x1627, 0x102b, 0x0b13,
            0x0743, 0x049f, 0x02e4, 0x01c9, 0x0118,
            0x00ab, 0x0068, 0x003f, 0x0027, 0x0017,
            0x000e, 0x0009, 0x0005, 0x0003, 0x0002
        };
        int b[20] = {
            0x47eb, 0x56d4, 0x635d, 0x6ced, 0x73b3,
            0x783d, 0x7b2d, 0x7d07, 0x7e2e, 0x7ee4,
            0x7f53, 0x7f97, 0x7fc0, 0x7fd9, 0x7fe8,
            0x7ff2, 0x7ff7, 0x7ffb, 0x7ffd, 0x7ffe
        };
        step = 0x4000;
        idx = x / step;
        res = 0x8000;
        if (idx <= 19) {
            const int *pb = b;
            int p = (x - (idx << 14) - (step >> 1)) * a[idx];
            res = (p >= 0 ? p + step : p - step) / 0x8000 + pb[idx];
        }
    }
    if (neg)
        res = 0x8000 - res;
    return res;
}
