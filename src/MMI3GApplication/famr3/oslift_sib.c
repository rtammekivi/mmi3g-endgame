/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_0958ad38[];
extern char d_09a6b4c0[];
int FUN_080641d0();
int FUN_08078aec();
int FUN_080949b0();
int FUN_08553328();
int FUN_085cbc70();
int FUN_089f74c0();
void FUN_089f74c0_v() __asm__("send_command");

void f_085534c4(void *a0, void *a1) __asm__("FUN_085534c4");
void f_085534c4(void *a0, void *a1)
{
    int t3;
    t3 = FUN_080949b0(F(a1, 20, int), F(a0, 532, int));
    if ((t3 == 0))
        goto L2;
    FUN_08553328(a0);
    return;
L2:
    ;
}

int f_085cbd04(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_085cbd04");
int f_085cbd04(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    FUN_080641d0(a5, (int)d_09a6b4c0);
    FUN_085cbc70(a0, a1, a2, a5);
    FUN_08078aec(a5, (int)d_0958ad38);
    return FUN_085cbc70(a0, a3, a4, a5);
}

void f_086a05bc(void *a0) __asm__("FUN_086a05bc");
void f_086a05bc(void *a0)
{
    FUN_089f74c0_v((F(a0, 12, int) + F(a0, 4, int)), 170, 0);
    FUN_089f74c0_v((F(a0, 12, int) + F(a0, 8, int)), 85, 0);
    FUN_089f74c0_v((F(a0, 12, int) + F(a0, 4, int)), 144, 0);
    FUN_089f74c0_v((F(a0, 12, int) + F(a0, 8, int)), 0, 0);
}

void f_086a0610(void *a0) __asm__("FUN_086a0610");
void f_086a0610(void *a0)
{
    FUN_089f74c0_v((F(a0, 12, int) + F(a0, 4, int)), 170, 0);
    FUN_089f74c0_v((F(a0, 12, int) + F(a0, 8, int)), 85, 0);
    FUN_089f74c0_v((F(a0, 12, int) + F(a0, 4, int)), 136, 0);
}
