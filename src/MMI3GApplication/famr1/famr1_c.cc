/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S0812249c { int m0; int m4; int m8; int m12; };
void g0812249c(int a, int b, int c) __asm__("FUN_08d25dec");
void f0812249c(S0812249c *p, const int *s) __asm__("FUN_0812249c");
void f0812249c(S0812249c *p, const int *s)
{
    p->m4 = *s;
    g0812249c(p->m8, p->m12, *s);
}

struct S081232a8 { int m0; int m4; int m8; int m12; };
void g081232a8(int a, int b, int c) __asm__("FUN_08d2ba20");
void f081232a8(S081232a8 *p, const int *s) __asm__("FUN_081232a8");
void f081232a8(S081232a8 *p, const int *s)
{
    p->m4 = *s;
    g081232a8(p->m8, p->m12, *s);
}

struct S08125464 { int m0; int m4; int m8; int m12; };
void g08125464(int a, int b, int c) __asm__("FUN_08d246b4");
void f08125464(S08125464 *p, const int *s) __asm__("FUN_08125464");
void f08125464(S08125464 *p, const int *s)
{
    p->m4 = *s;
    g08125464(p->m8, p->m12, *s);
}

struct S08125e34 { int m0; int m4; int m8; int m12; };
void g08125e34(int a, int b, int c) __asm__("FUN_08d26fcc");
void f08125e34(S08125e34 *p, const int *s) __asm__("FUN_08125e34");
void f08125e34(S08125e34 *p, const int *s)
{
    p->m4 = *s;
    g08125e34(p->m8, p->m12, *s);
}
