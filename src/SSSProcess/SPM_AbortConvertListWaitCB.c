/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_08144e44[];
extern char s_08144e80[];
int FUN_080490b8();
int FUN_080758a8();
int FUN_08077bb4();

int SPM_AbortConvertListWaitCB(int a0, int a1) __asm__("FUN_08072524");

int SPM_AbortConvertListWaitCB(int a0, int a1)
{
    int t4, t5, t7, t8, t10, t11, t14;
    if (!(((a0 == 0) | (a1 == 0)) == 0)) {
        t14 = 1;
        goto L7;
    }
    t4 = FUN_080758a8(F(a0, 12, int), 1);
    if ((t4 == 1))
        goto L3;
    t5 = F(a0, 0, int);
    t10 = t5;
    t11 = (int)s_08144e44;
    goto L5;
L3:
    t7 = FUN_08077bb4(F(a0, 12, int));
    if ((t7 == 1))
        goto L6;
    t8 = F(a0, 0, int);
    t10 = t8;
    t11 = (int)s_08144e80;
L5:
    FUN_080490b8(t10, t11);
L6:
    t14 = 0;
L7:
    return t14;
}
