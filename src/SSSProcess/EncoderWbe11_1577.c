/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048168();
int FUN_08049454();
int FUN_080b2090();
int FUN_0810f81c();
int FUN_0810f8b8();
void FUN_08049454_v() __asm__("FUN_08049454");
void FUN_080b2090_v() __asm__("FUN_080b2090");
void FUN_080b20f8_v() __asm__("FUN_080b20f8");
void FUN_0810f81c_v() __asm__("FUN_0810f81c");

void EncoderWbe11_1577(int a0) __asm__("FUN_080b20f8");

void EncoderWbe11_1577(int a0)
{
    int t1, t3;
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L4;
    FUN_080b2090_v(t1);
    t3 = F(t1, 8, int);
    if ((F(t1, 8, int) == 0))
        goto L3;
    FUN_0810f81c_v(t3);
L3:
    FUN_08049454_v(F(a0, 0, int));
    F(a0, 0, int) = 0;
L4:
    ;
}

int EncoderWbe11_1578(int a0, int a1) __asm__("FUN_080b2140");

int EncoderWbe11_1578(int a0, int a1)
{
    int t1, t2, t4;
    t1 = FUN_08048168(2836, 1);
    F(a0, 0, int) = t1;
    if ((t1 == 0)) {
        t4 = 50704;
        goto L4;
    }
    t2 = FUN_0810f8b8(a1);
    F(t1, 8, int) = t2;
    if (!(t2 == 0))
        goto L3;
    FUN_080b20f8_v(a0);
    t4 = 50817;
    goto L4;
L3:
    F(t1, 12, int) = 0;
    F(t1, 16, int) = 0;
    F(t1, 20, int) = 0;
    F(t1, 24, int) = 0;
    F(t1, 2832, int) = 0;
    t4 = 0;
L4:
    return t4;
}
