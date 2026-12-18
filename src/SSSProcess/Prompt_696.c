/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_08131c70[];
int FUN_080490b8();
int FUN_08053e3c();

void Prompt_696(int a0) __asm__("FUN_08061bfc");

void Prompt_696(int a0)
{
    int t2;
    if ((a0 == 0))
        goto L4;
    if ((F(a0, 0, int) == 0))
        goto L4;
    t2 = FUN_08053e3c(a0, 1);
    if ((t2 == 1))
        goto L4;
    FUN_080490b8(F(a0, 0, int), (int)s_08131c70);
    return;
L4:
    ;
}
