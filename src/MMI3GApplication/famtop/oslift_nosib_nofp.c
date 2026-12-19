/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls -fomit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
void FUN_0807e79c_v() __asm__("FUN_0807e79c");

void f_0924b57c(void *a0) __asm__("FUN_0924b57c");
void f_0924b57c(void *a0)
{
    int t1;
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L2;
    FUN_0807e79c_v(t1);
L2:
    F(a0, 0, int) = 0;
    F(a0, 4, int) = 0;
}
