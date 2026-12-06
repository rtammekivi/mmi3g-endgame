/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
void B848157c(int) __asm__("FUN_0848157c");
void P1_084a4754(int) __asm__("FUN_084a2b18");
void P2_084a4754(int) __asm__("FUN_084a2b38");
int G_084a4754(int *, int) __asm__("FUN_084a2f40");
void C_084a4754(int *, int) __asm__("FUN_084a33c4");
void A_084a4754(int, int *) __asm__("FUN_084a473c");
void D_084a4754(int *) __asm__("FUN_084a1c84");
void P1_084b6184(int) __asm__("FUN_084b2418");
void P2_084b6184(int) __asm__("FUN_084a85ac");
int G_084b6184(int *, int) __asm__("FUN_084b4028");
void C_084b6184(int *, int) __asm__("FUN_084b40f4");
void A_084b6184(int, int *) __asm__("FUN_084b616c");
void D_084b6184(int *) __asm__("FUN_084af79c");
void P1_084c05a8(int) __asm__("FUN_084be91c");
void P2_084c05a8(int) __asm__("FUN_084be93c");
int G_084c05a8(int *, int) __asm__("FUN_084beea8");
void C_084c05a8(int *, int) __asm__("FUN_084bf354");
void A_084c05a8(int, int *) __asm__("FUN_084c0590");
void D_084c05a8(int *) __asm__("FUN_084bde70");

void FUN_084a4754(int a, int *o)
{
    int fr[3];
    B848157c(a);
    *(int *)a = 0x952dfd0;
    P1_084a4754(a + 4);
    P2_084a4754(a + 28);
    for (int i = 0; i < *o;) {
        C_084a4754(fr, G_084a4754(o, i++));
        A_084a4754(a, fr);
        D_084a4754(fr);
    }
}

void FUN_084b6184(int a, int *o)
{
    int fr[3];
    B848157c(a);
    *(int *)a = 0x9537390;
    P1_084b6184(a + 4);
    P2_084b6184(a + 28);
    for (int i = 0; i < *o;) {
        C_084b6184(fr, G_084b6184(o, i++));
        A_084b6184(a, fr);
        D_084b6184(fr);
    }
}

void FUN_084c05a8(int a, int *o)
{
    int fr[3];
    B848157c(a);
    *(int *)a = 0x95399cc;
    P1_084c05a8(a + 4);
    P2_084c05a8(a + 28);
    for (int i = 0; i < *o;) {
        C_084c05a8(fr, G_084c05a8(o, i++));
        A_084c05a8(a, fr);
        D_084c05a8(fr);
    }
}
}
