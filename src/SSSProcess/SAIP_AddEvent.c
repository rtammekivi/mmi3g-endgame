/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

extern char s_0815adb8[];
extern char s_0815ade4[];
int FUN_0809466c();
int FUN_0809b258();
int FUN_0809b368();

int SAIP_AddEvent(int a0, int a1) __asm__("FUN_080989a4");

int SAIP_AddEvent(int a0, int a1)
{
    int t2, t4;
    t4 = 5;
    if ((a0 == 0))
        goto L4;
    t4 = 4;
    if ((a1 == 0))
        goto L4;
    t2 = FUN_0809b258(F(a0, 180, int), a1);
    t4 = t2;
    if ((t2 == 1))
        goto L4;
    FUN_0809466c(a0, (int)s_0815adb8);
    t4 = t2;
L4:
    return t4;
}

int SAIP_RemoveEvent(int a0, int a1) __asm__("FUN_080989f0");

int SAIP_RemoveEvent(int a0, int a1)
{
    int t2, t4;
    t4 = 5;
    if ((a0 == 0))
        goto L4;
    t4 = 4;
    if ((a1 == 0))
        goto L4;
    t2 = FUN_0809b368(F(a0, 180, int), a1);
    t4 = t2;
    if ((t2 == 1))
        goto L4;
    FUN_0809466c(a0, (int)s_0815ade4);
    t4 = t2;
L4:
    return t4;
}
