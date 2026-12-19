/* asmtree-cflags: -gcc=3.3 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
int FUN_0807d964();
int FUN_08609c70();
int FUN_08609c86();
int FUN_086ec8d8();

int f_086e54f4(void *a0) __asm__("FUN_086e54f4");
int f_086e54f4(void *a0)
{
    int t1, t2, t3, t4, t6;
    t1 = FUN_08609c70((a0 + 44));
    if (!(t1 == 0)) {
        t6 = 0;
        goto L2;
    }
    t2 = FUN_08609c86((a0 + 44));
    t3 = FUN_086ec8d8((a0 + 4), t2, 2, 0);
    t4 = !(t3 == -1);
    t6 = t4;
L2:
    return t6;
}

int f_0885a508(void *a0, int a1, void *a2) __asm__("FUN_0885a508");
int f_0885a508(void *a0, int a1, void *a2)
{
    int t2, t6;
    t6 = 0;
    if (!((unsigned)(F(a2, 16, int) << 3) > (unsigned)a1))
        goto L3;
    t2 = FUN_0807d964(a2);
    t6 = 0;
    if (((((unsigned char)F((((unsigned)((unsigned)a1 >> 2) >> 1) + t2), 0, char) >> (a1 & 7)) & 1) == 0))
        goto L3;
    t6 = 1;
L3:
    return t6;
}

int f_0887794c(void *a0, int a1, void *a2) __asm__("FUN_0887794c");
int f_0887794c(void *a0, int a1, void *a2)
{
    int t2, t6;
    t6 = 0;
    if (!((unsigned)(F(a2, 16, int) << 3) > (unsigned)a1))
        goto L3;
    t2 = FUN_0807d964(a2);
    t6 = 0;
    if (((((unsigned char)F((((unsigned)((unsigned)a1 >> 2) >> 1) + t2), 0, char) >> (a1 & 7)) & 1) == 0))
        goto L3;
    t6 = 1;
L3:
    return t6;
}
