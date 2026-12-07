/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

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

void d08424bb4(char *self) __asm__("FUN_08424bb4");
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

void d08424bb4(char *self)
{
    body08424bb4(self);
}

