/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0809a188();
int FUN_0809a3fc();

int SAIP_1193(int a0, int a1) __asm__("FUN_080982a8");

int SAIP_1193(int a0, int a1)
{
    int t2, t3;
    if ((a0 == 0)) {
        t3 = 3;
        goto L3;
    }
    if ((a1 == 0)) {
        t3 = 4;
        goto L3;
    }
    t2 = FUN_0809a188(F(a0, 176, int), a1);
    t3 = t2;
L3:
    return t3;
}

int SAIP_1194(int a0) __asm__("FUN_080982d0");

int SAIP_1194(int a0)
{
    int t3, t4;
    if ((a0 == 0)) {
        t4 = 3;
        goto L2;
    }
    t3 = FUN_0809a3fc(F(a0, 176, int), F(a0, 108, int));
    t4 = t3;
L2:
    return t4;
}
