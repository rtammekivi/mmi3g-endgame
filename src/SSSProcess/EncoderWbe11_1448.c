/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int EncoderWbe11_1448(int a0) __asm__("FUN_080a6f50");

int EncoderWbe11_1448(int a0)
{
    int t1, t2, t3, t4, t5, t9, t14;
    if ((a0 == 0)) {
        t14 = 0;
        goto L5;
    }
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0)) {
        t14 = 0;
        goto L5;
    }
    t2 = F(t1, 0, short);
    t3 = 0;
    t4 = t2;
    t5 = (t1 + 2);
L3:
    if ((t4 == 0)) {
        t14 = t3;
        goto L5;
    }
    t9 = F(t5, 0, short);
    t3 = (t3 + 1);
    t4 = t9;
    t5 = (t5 + 2);
    goto L3;
L5:
    return t14;
}
