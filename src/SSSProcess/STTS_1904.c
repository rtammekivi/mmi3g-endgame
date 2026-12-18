/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048edc();
int FUN_0804af74();

int STTS_1904(int a0) __asm__("FUN_080dd154");

int STTS_1904(int a0)
{
    int t1, t4;
    t1 = FUN_0804af74(a0, 135678816);
    if ((t1 == 0)) {
        t4 = 7;
        goto L2;
    }
    FUN_08048edc(t1);
    t4 = 0;
L2:
    return t4;
}
