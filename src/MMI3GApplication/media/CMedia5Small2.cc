/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN4R366C1Ev=0x091825b2 */

extern char hbEmptyString[] __asm__("d_09a31390");
void *ms804b7cc(void *p, int v, unsigned n) __asm__("FUN_0804b7cc");

void f0879d86c(char *p) __asm__("FUN_0879d86c");
void f0879d86c(char *p)
{
    *(char **)(p + 20) = hbEmptyString;
    *(char **)(p + 24) = hbEmptyString;
}

void h8775f34(char *p) __asm__("FUN_08775f34");
void f08775fe4(char *p) __asm__("FUN_08775fe4");
void f08775fe4(char *p)
{
    *(int *)(p + 0x1ab0) = 1;
    *(int *)(p + 0x1ac0) = 1;
    h8775f34(p);
}

struct Pr { int a, b; };
struct R366 {
    int a, b, c;
    R366();
};

R366 f0879366c(const int *p) __asm__("FUN_0879366c");
R366 f0879366c(const int *p)
{
    R366 r;
    r.c = p[4];
    *(Pr *)&r = *(const Pr *)(p + 2);
    return r;
}

extern char vt0962570c[] __asm__("d_0962570c");
extern char vt0962577c[] __asm__("d_0962577c");
void b87936a0(void *p) __asm__("FUN_087936a0");
void b879371c(void *p) __asm__("FUN_0879371c");

void f087937e0(int *p) __asm__("FUN_087937e0");
void f087937e0(int *p)
{
    b87936a0(p);
    p[4] = 0;
    p[0] = (int)vt0962570c;
    *(long long *)(p + 5) = 0;
    p[7] = 0;
}

void f08793894(int *p) __asm__("FUN_08793894");
void f08793894(int *p)
{
    b879371c(p);
    p[0] = (int)vt0962577c;
    *(long long *)(p + 5) = 0;
    p[7] = (int)hbEmptyString;
}

int g8775fe4(char *self) __asm__("FUN_08775fe4");
void h877527c(char *self) __asm__("FUN_0877527c");
void f08776004(char *self, const Pr *p) __asm__("FUN_08776004");
void f08776004(char *self, const Pr *p)
{
    *(Pr *)(self + 0x1a7c + 24) = *p;
    if (g8775fe4(self))
        h877527c(self);
}

struct G108 { char p[108]; int m108; int m112; const int &a() const { return m108; } const int &b() const { return m112; } };
void h8794380(void *p, int *x) __asm__("FUN_08794380");
void f0879aaf0(char *self) __asm__("FUN_0879aaf0");
void f0879aaf0(char *self)
{
    int one;
    int *d = (int *)(self + 0x5fc);
    d[2] = ((G108 *)*(char **)(self + 8))->a();
    d[1] = ((G108 *)*(char **)(self + 8))->b();
    one = 1;
    h8794380(self + 48, &one);
}

extern char vt095ffc60[] __asm__("d_095ffc60");
void h844cc2c(void *p) __asm__("FUN_0844cc2c");
void h844d5d8(void *p) __asm__("FUN_0844d5d8");
void del807e414(void *p) __asm__("FUN_0807e414");

void f0879d174(int *p) __asm__("FUN_0879d174");
void f0879d174(int *p)
{
    p[0] = (int)vt095ffc60;
    if (p[5])
        h844cc2c((void *)p[5]);
    h844d5d8(p);
    del807e414(p);
}
