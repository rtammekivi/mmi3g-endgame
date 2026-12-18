/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08047cb4();
int FUN_08048168();
int FUN_0804ad98();

int SCLList_1016(int a0, int a1) __asm__("FUN_0808470c");

int SCLList_1016(int a0, int a1)
{
    int t1, t3, t4, t8;
    t8 = 1;
    t1 = ((a0 == 0) | (a1 == 0));
    if (!(((a0 == 0) | (a1 == 0)) == 0))
        goto L3;
    t3 = FUN_08047cb4(a1);
    if ((t3 == 0))
        goto L3;
    t4 = FUN_08048168((t3 + 1), 1);
    F(a0, 56, int) = t4;
    if (!(t4 == 0))
        goto L4;
L3:
    t8 = 0;
    goto L5;
L4:
    FUN_0804ad98(t4, a1, t3);
    F((t3 + F(a0, 56, int)), 0, char) = t1;
    F(a0, 8, int) = ((F(a0, 8, int) + t3) + 1);
L5:
    return t8;
}
