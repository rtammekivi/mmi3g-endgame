/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049304();

int SCLList_980(int a0, int a1, int a2) __asm__("FUN_08082c38");

int SCLList_980(int a0, int a1, int a2)
{
    int fr[1];
    int t1, t2, t3;
    t3 = 0;
    if ((a0 == 0))
        goto L4;
    t1 = a1;
    if ((a2 == 0))
        goto L3;
    t1 = ((a1 & -256) | (a2 + 48));
L3:
    t2 = FUN_08049304(a0, t1, (int)fr);
    t3 = t2;
L4:
    return t3;
}
