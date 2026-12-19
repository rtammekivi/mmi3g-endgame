/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls -fomit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
void FUN_080b675c_v() __asm__("FUN_080b675c");

void f_080b8bb8(void *a0, void *a1) __asm__("FUN_080b8bb8");
void f_080b8bb8(void *a0, void *a1)
{
    F(a0, 4, int) = 0;
    F(a0, 0, int) = a1;
    if ((a1 == 0))
        goto L2;
    FUN_080b675c_v(a1);
L2:
    F(a0, 4, int) = (F(a0, 4, int) + 1);
}
