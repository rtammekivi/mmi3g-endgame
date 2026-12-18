/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_081587a4[];
extern char s_081587dc[];
int FUN_08049844();
int FUN_0809466c();

void SAIP_1179(int a0) __asm__("FUN_080950c0");

void SAIP_1179(int a0)
{
    int t2, t3;
    if ((a0 == 0))
        goto L5;
    if (!(F(a0, 88, int) == 1))
        goto L5;
    t2 = F(a0, 84, int);
    if ((F(a0, 84, int) == 0))
        goto L5;
    t3 = FUN_08049844(t2);
    if ((t3 == 0))
        goto L5;
    FUN_0809466c(a0, (int)s_081587a4);
    return;
L5:
    ;
}

void SAIP_1180(int a0) __asm__("FUN_0809510c");

void SAIP_1180(int a0)
{
    int t2, t3;
    if ((a0 == 0))
        goto L5;
    if (!(F(a0, 88, int) == 1))
        goto L5;
    t2 = F(a0, 80, int);
    if ((F(a0, 80, int) == 0))
        goto L5;
    t3 = FUN_08049844(t2);
    if ((t3 == 0))
        goto L5;
    FUN_0809466c(a0, (int)s_081587dc);
    return;
L5:
    ;
}
