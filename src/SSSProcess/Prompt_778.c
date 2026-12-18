/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_081407e8[];
extern char s_0814081c[];
int FUN_080490b8();
int FUN_0806d9b8();

int Prompt_778(int a0, int a1) __asm__("FUN_0806e8b0");

int Prompt_778(int a0, int a1)
{
    int t1, t2, t3, t4, t5, t7;
    t7 = 0;
    if ((a0 == 0))
        goto L6;
    if (!(a1 == 0))
        goto L3;
    t1 = F(a0, 4, int);
    t4 = t1;
    t5 = (int)s_081407e8;
    goto L5;
L3:
    t2 = FUN_0806d9b8(a0, 135525260, 1);
    if ((t2 == 0))
        goto L7;
    t3 = F(a0, 4, int);
    t4 = t3;
    t5 = (int)s_0814081c;
L5:
    FUN_080490b8(t4, t5);
L6:
    t7 = 1;
L7:
    return t7;
}
