/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08600c20 __asm__("d_09ce2e24");
extern const char fmt08600c20[] __asm__("s_0959e650");
extern const char err08600c20[] __asm__("s_0959e688");
extern char *obj08600c20 __asm__("d_09a383cc");
int f08600c20() __asm__("FUN_08600c20");
int f08600c20()
{
    CHBTrace trace(&trace08600c20);
    trace.info(fmt08600c20);
    char *o = obj08600c20;
    if (o == 0)
        trace.error(err08600c20);
    else
        (*(void (**)(char *))(*(char **)o + 64 + 28))(o);
    return 1;
}

extern const CHBTraceInfo trace08601454 __asm__("d_09ce2eb4");
extern const char err08601454[] __asm__("s_0959ec60");
extern const char str08601454[] __asm__("s_0959eca8");
int a08601454(char *p, const char *s) __asm__("FUN_0806a1b8");
int b08601454(char *p) __asm__("FUN_086012f4");
int f08601454(char *self) __asm__("FUN_08601454");
int f08601454(char *self)
{
    CHBTrace trace(&trace08601454);
    if (*(int *)(self + 0x110) != 0) {
        trace.error(err08601454);
        return 0;
    }
    a08601454(self + 0x114, str08601454);
    b08601454(self);
    return 1;
}

void a08601504(char *p) __asm__("FUN_0807c6b4");
void b08601504(char *p) __asm__("FUN_0807c6cc");
int f08601504(char *self, int p) __asm__("FUN_08601504");
int f08601504(char *self, int p)
{
    char *m = self + 0x118;
    a08601504(m);
    (*(void (**)(char *, int))(*(char **)self + 16))(self, p);
    *(int *)(self + 0xfc + 36) = 0;
    *(int *)(self + 0xfc + 40) = 0;
    b08601504(m);
    return 1;
}

extern char vt086007ec[] __asm__("d_0959e3d0");
extern const char str086007ec[] __asm__("s_0959e460");
int a086007ec(char *p) __asm__("FUN_0808001c");
int b086007ec(char *p) __asm__("FUN_08082e10");
void c086007ec(char *p) __asm__("FUN_0807ff4c");
void d086007ec(char *p) __asm__("FUN_08c78280");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void operator delete(void *);
void f086007ec(char *self) __asm__("FUN_086007ec");
void f086007ec(char *self)
{
    char *m = self + 44;
    *(char **)self = vt086007ec;
    if (a086007ec(m) == 0) {
        if (b086007ec(m) > 2)
            hbAssertFailed(45, str086007ec);
    }
    c086007ec(m);
    d086007ec(self);
    operator delete(self);
}

int f08601564(char *self, int p) __asm__("FUN_08601564");
int f08601564(char *self, int p)
{
    char *m = self + 0x118;
    a08601504(m);
    (*(void (**)(char *, int))(*(char **)self + 32))(self, p);
    b08601504(m);
    return 1;
}

int f086015b8(char *self, int p) __asm__("FUN_086015b8");
int f086015b8(char *self, int p)
{
    char *m = self + 0x118;
    a08601504(m);
    (*(void (**)(char *, int))(*(char **)self + 36))(self, p);
    b08601504(m);
    return 1;
}

void g0860172c(char *self) __asm__("FUN_08601674");
int f0860172c(char *self, int p) __asm__("FUN_0860172c");
int f0860172c(char *self, int p)
{
    char *m = self + 0x118;
    a08601504(m);
    (*(void (**)(char *, int))(*(char **)self + 24))(self, p);
    *(int *)(self + 0x124) = 1;
    g0860172c(self);
    b08601504(m);
    return 1;
}

int f08601794(char *self, int p) __asm__("FUN_08601794");
int f08601794(char *self, int p)
{
    char *m = self + 0x118;
    a08601504(m);
    (*(void (**)(char *, int))(*(char **)self + 20))(self, p);
    *(int *)(self + 0x120) = 1;
    g0860172c(self);
    b08601504(m);
    return 1;
}

extern const CHBTraceInfo trace08601674 __asm__("d_09ce2e54");
extern const char log08601674[] __asm__("s_0959ecb8");
extern const char dbg08601674[] __asm__("s_0959ecbc");
void l08601674(int a, int b, const char *fmt, const char *name, int c, int d) __asm__("FUN_09028aec");
void f08601674(char *self) __asm__("FUN_08601674");
void f08601674(char *self)
{
    CHBTrace trace(&trace08601674);
    char *s = self + 0xfc;
    if (*(int *)(s + 36) == 1 && *(int *)(s + 40) == 1) {
        char *p = self + 112;
        char *name = *(char **)p + 17;
        if (name) {
            char *q = self + 116;
            l08601674(0, *(int *)q, log08601674, *(char **)p + 17, 0, 0);
            if (trace.isEnabled(64))
                trace.debug(dbg08601674, *(char **)p + 17, *(int *)q);
            *(int *)(s + 36) = 0;
            *(int *)(s + 40) = 0;
        }
    }
}
