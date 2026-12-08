/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct S08656010 { char pad[124 + 28]; const void *info; };
char *f08656010(char *self) __asm__("FUN_08656010");
char *f08656010(char *self)
{
    char *r = self + 4;
    G g(((S08656010 *)self)->info);
    return r;
}

struct S0868659c { char pad[124 + 8]; const void *info; };
char *f0868659c(char *self) __asm__("FUN_0868659c");
char *f0868659c(char *self)
{
    char *r = self + 16;
    G g(((S0868659c *)self)->info);
    return r;
}

struct S08687854 { char pad[124 + 8]; const void *info; };
char *f08687854(char *self) __asm__("FUN_08687854");
char *f08687854(char *self)
{
    char *r = self + 76;
    G g(((S08687854 *)self)->info);
    return r;
}

struct S08688164 { char pad[124 + 8]; const void *info; };
char *f08688164(char *self) __asm__("FUN_08688164");
char *f08688164(char *self)
{
    char *r = self + 100;
    G g(((S08688164 *)self)->info);
    return r;
}

struct S086d7df4 { char pad[64 + 12]; const void *info; };
char *f086d7df4(char *self) __asm__("FUN_086d7df4");
char *f086d7df4(char *self)
{
    char *r = self + 32;
    G g(((S086d7df4 *)self)->info);
    return r;
}

struct S086d7e38 { char pad[64 + 12]; const void *info; };
char *f086d7e38(char *self) __asm__("FUN_086d7e38");
char *f086d7e38(char *self)
{
    char *r = self + 44;
    G g(((S086d7e38 *)self)->info);
    return r;
}

struct S086d7ed0 { char pad[64 + 12]; const void *info; };
char *f086d7ed0(char *self) __asm__("FUN_086d7ed0");
char *f086d7ed0(char *self)
{
    char *r = self + 56;
    G g(((S086d7ed0 *)self)->info);
    return r;
}
