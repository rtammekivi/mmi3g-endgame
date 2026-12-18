/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int TtsUtil_1851(int a0, int a1, int a2, int a3) __asm__("FUN_080d4b3c");

int TtsUtil_1851(int a0, int a1, int a2, int a3)
{
    int t7, t8;
    if (!(F(a0, 744, int) == 0)) {
        t8 = a3;
        goto L4;
    }
    t7 = ((int (*)())F(a0, 180, int))((F(a0, 760, int) + ((a1 * F(a0, 160, int)) << 2)), (F(a0, 760, int) + ((a2 * F(a0, 160, int)) << 2)));
    if ((t7 > 0)) {
        t8 = 1;
        goto L4;
    }
    if ((t7 == 0)) {
        t8 = a3;
        goto L4;
    }
    t8 = 0;
L4:
    return t8;
}
