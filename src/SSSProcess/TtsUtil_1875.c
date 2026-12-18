/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08112754();

int TtsUtil_1875(void) __asm__("FUN_080db1d0");

int TtsUtil_1875(void)
{
    int t1, t2, t3;
    t1 = FUN_08112754();
    if ((t1 == 0)) {
        t3 = 0;
        goto L2;
    }
    t2 = F(t1, 8, int);
    F(F(t1, 8, int), 1404, int) = 0;
    F(t2, 17172, int) = 0;
    F(t2, 17156, int) = 135677000;
    F(t2, 17160, int) = 135675976;
    F(t2, 17164, int) = 135674952;
    t3 = t1;
L2:
    return t3;
}
