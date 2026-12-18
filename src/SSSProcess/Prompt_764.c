/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();

void Prompt_764(int a0) __asm__("FUN_0806d7a0");

void Prompt_764(int a0)
{
    if ((a0 == 0))
        goto L2;
    FUN_08049454();
    return;
L2:
    ;
}
