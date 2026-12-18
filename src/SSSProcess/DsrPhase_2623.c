/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08047e58();
void FUN_08047e58_v() __asm__("FUN_08047e58");

int DsrPhase_2623(int a0) __asm__("FUN_08110540");

int DsrPhase_2623(int a0)
{
    int t5, t6, t9;
    t5 = a0;
    t6 = 0;
L1:
    if ((t5 == 0))
        goto L3;
    FUN_08047e58_v(F(t5, 12, int), 0);
    t9 = F(t5, 184, int);
    t5 = t9;
    t6 = (t6 + 1);
    goto L1;
L3:
    return t6;
}
