extern int fn_24b40(void *q, void *p, float *e, int n) __asm__("FUN_00024b40");

void scale_ring(float *buf, int pos, int n1, int n, float scale, void *p, void *q)
{
    int n2 = n - n1;
    float *e = buf + pos;

    if (p != 0)
        fn_24b40(q, p, e, n1);
    while (n1 > 0) {
        *e++ *= scale;
        n1--;
    }
    if (n2 > 0) {
        if (q != 0)
            fn_24b40(q, p, buf, n2);
        while (n2 > 0) {
            *buf++ *= scale;
            n2--;
        }
    }
}
