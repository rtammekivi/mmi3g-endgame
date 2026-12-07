/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct S08424d38 {
    char m_pad[0x2bc];
    int m_2bc;
    char *m_2c0;
};
extern const CHBTraceInfo ti08424d38 __asm__("d_09cdb924");
extern const char sa08424d38[] __asm__("s_0950f470");
extern const char sb08424d38[] __asm__("s_0950f4a8");
char *h086ef5bc(char *a, char *b, char *c) __asm__("FUN_086ef5bc");
void f08424d38(S08424d38 *self) __asm__("FUN_08424d38");

void f08424d38(S08424d38 *self)
{
    CHBTrace trace(&ti08424d38);
    if (self->m_2c0)
        trace.error(sa08424d38);
    else {
        trace.info(sb08424d38);
        self->m_2c0 = h086ef5bc((char *)self + 0x2b8, (char *)self, (char *)self + 20);
    }
    char *o = self->m_2c0;
    if (o)
        (*(void (**)(char *))(*(char **)o + 8))(o);
}

void d08424c80(char *self) __asm__("FUN_08424c80");
struct Q08424bb4 {
    int m_0;
    char *m_4;
    char *m_8;
};
extern char vta08424bb4[] __asm__("d_0950f328");
extern char vtb08424bb4[] __asm__("d_0950f33c");
extern char vtc08424bb4[] __asm__("d_0950f464");
void a08390870(char *o, unsigned code, char *s) __asm__("FUN_08390870");
void b083907fc(char *o) __asm__("FUN_083907fc");
void c086ef588(char *o) __asm__("FUN_086ef588");
void d08391aa4(char *o) __asm__("FUN_08391aa4");
void e08426800(char *o) __asm__("FUN_08426800");
void g080753b4(char *o) __asm__("FUN_080753b4");
void del0807e414(char *o) __asm__("FUN_0807e414");

static inline void body08424bb4(char *self)
{
    char *b = self + 20;
    *(char **)self = vta08424bb4;
    *(char **)b = vtb08424bb4;
    char *s = self + 0x2a8;
    *(char **)s = vtc08424bb4;
    Q08424bb4 *q = (Q08424bb4 *)(self + 0x2bc);
    if (q->m_4)
        (*(void (**)(char *))(*(char **)q->m_4 + 4))(q->m_4);
    q->m_4 = 0;
    if (q->m_8) {
        a08390870(q->m_8, 0xc0000005, s);
        b083907fc(q->m_8);
    }
    q->m_8 = 0;
    c086ef588(self + 0x2b8);
    d08391aa4(s);
    e08426800(b);
    g080753b4(self);
}

void d08424c80(char *self)
{
    body08424bb4(self);
    del0807e414(self);
}

extern char vta08369314[] __asm__("d_0949665c");
extern char vtb08369314[] __asm__("d_094966c4");
extern char vtc08369314[] __asm__("d_09496730");
void a083692d4(char *o) __asm__("FUN_083692d4");
void b08523fc4(char *o) __asm__("FUN_08523fc4");
void c08077774(char *o) __asm__("FUN_08077774");
void d0836bb24(char *o) __asm__("FUN_0836bb24");
void e08368a80(char *o) __asm__("FUN_08368a80");
void d08369314(char *self) __asm__("FUN_08369314");

static inline void body08369314(char *self)
{
    unsigned i = 0;
    *(char **)self = vta08369314;
    *(char **)(self + 20) = vtb08369314;
    *(char **)(self + 24) = vtc08369314;
    char **p = (char **)(self + 0x3dc);
    do {
        char *e = *p++;
        if (e) {
            a083692d4(e);
            del0807e414(e);
        }
        i++;
    } while (i <= 35);
    b08523fc4(self + 0x368);
    c08077774(self + 0x364);
    d0836bb24(self + 24);
    e08368a80(self + 20);
    g080753b4(self);
}

void d08369314(char *self)
{
    body08369314(self);
    del0807e414(self);
}
