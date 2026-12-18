/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void STTS_1903(int a0, int a1, int a2) __asm__("FUN_080dd134");

void STTS_1903(int a0, int a1, int a2)
{
    if ((F(a0, 0, int) >= a1))
        goto L2;
    F(a0, 0, int) = a1;
L2:
    if (!(F(a0, 0, int) > a2))
        goto L4;
    F(a0, 0, int) = a2;
L4:
    ;
}
