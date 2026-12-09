#define W(o) (((int *)s)[(o) / 4])
#define P(o) ((void *)((char *)s + (o)))
#define FL(o) (((float *)s)[(o) / 4])

extern int fn_17b60(float f0, float f1, float f2, float f3, float f4, int a, int b, int c, int d, int e0, void *e1,
                    int e2, int e3, int e4, int e5, int e6, int e7) __asm__("FUN_00017b60");

int call_17b60(int a, int *s, int c)
{
    fn_17b60(FL(0xe8), FL(0xec), FL(0xf0), FL(0xd0), FL(0xdc), W(136), W(152), s[0], W(156), W(0xf4), P(0xf8), W(0xcc),
             W(0xe0), a, W(0xe4), c, W(0xfc));
    return 0;
}
