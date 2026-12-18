/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_08156a44[];
extern char s_08156a4c[];
int FUN_08048168();
int FUN_08049b00();
int FUN_0804ad98();

int SCLList_1103(int a0, int a1) __asm__("FUN_08090ca8");

int SCLList_1103(int a0, int a1)
{
    int fr[2];
    int t3, t5, t9;
    t9 = 0;
    F((int)fr, 0, int) = 0;
    F((int)fr, 4, int) = 0;
    if ((((a0 == 0) | (a1 == 0)) == 0))
        goto L2;
    t9 = 1;
    goto L7;
L2:
    t3 = FUN_08049b00(a0, (int)s_08156a44, (int)s_08156a4c, ((int)fr + 4), (int)fr);
    if ((t3 == 0))
        goto L4;
    t9 = 7;
    goto L7;
L4:
    t5 = FUN_08048168((F((int)fr, 0, int) + 1), 1);
    F(a1, 0, int) = t5;
    if (!(t5 == 0))
        goto L6;
    t9 = 2;
    goto L7;
L6:
    FUN_0804ad98(t5, F((int)fr, 4, int), F((int)fr, 0, int));
L7:
    return t9;
}
