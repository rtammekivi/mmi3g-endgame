/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080fc068();
int FUN_080fc09c();
void FUN_080fc068_v() __asm__("FUN_080fc068");
void FUN_080fc09c_v() __asm__("FUN_080fc09c");

void EncoderWbe11_1474(int a0, int a1) __asm__("FUN_080a7aec");

void EncoderWbe11_1474(int a0, int a1)
{
    int t1;
    t1 = F(a0, 80, int);
    if (!((unsigned)F(a0, 80, int) >= (unsigned)F(a0, 32, int)))
        goto L2;
    F(a0, 72, int) = 12;
    goto L3;
L2:
    F(((t1 << 2) + F(a0, 76, int)), 0, int) = a1;
    FUN_080fc068_v(F(a0, 172, int), F(a0, 80, int));
    F(a0, 80, int) = (F(a0, 80, int) + 1);
L3:
    ;
}

void EncoderWbe11_1475(int a0, int a1) __asm__("FUN_080a7b2c");

void EncoderWbe11_1475(int a0, int a1)
{
    int t1;
    t1 = F(a0, 80, int);
    if (!((unsigned)F(a0, 80, int) >= (unsigned)F(a0, 32, int)))
        goto L2;
    F(a0, 72, int) = 12;
    goto L3;
L2:
    F(((t1 << 2) + F(a0, 76, int)), 0, int) = a1;
    FUN_080fc09c_v(F(a0, 172, int), F(a0, 80, int));
    F(a0, 80, int) = (F(a0, 80, int) + 1);
L3:
    ;
}
