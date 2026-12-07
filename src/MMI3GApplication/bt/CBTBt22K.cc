/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089850b0 __asm__("d_09d06858");
extern const char msg089850b0[] __asm__("s_096f99e8");
extern char objA089850b0[] __asm__("d_09d063e4");
extern char objB089850b0[] __asm__("d_09d06520");
extern char *gObj089850b0 __asm__("d_09a5045c");
void look089850b0(char *a, char *b, int *v) __asm__("FUN_0807c07c");

struct Vt22K;
struct Dev22K {
    Vt22K *m_vt;
};
typedef void (*Fn22K)(Dev22K *, int);
struct Vt22K {
    char m_pad[0x60];
    Fn22K m_60;
};
Dev22K *getDev22K(char *o) __asm__("FUN_089843f8");

class CSms22L {
public:
    int f089850b0() __asm__("FUN_089850b0");
};

int CSms22L::f089850b0()
{
    CHBTrace trace(&trace089850b0);
    int v;
    look089850b0(objB089850b0, objA089850b0, &v);
    trace.info(msg089850b0, v);
    if (v <= 0) {
        Dev22K *d = getDev22K(gObj089850b0);
        d->m_vt->m_60(d, 0);
    } else {
        Dev22K *d = getDev22K(gObj089850b0);
        d->m_vt->m_60(d, 1);
    }
    return 0;
}

struct Sub22M {
    int m_0;
    int m_4;
};

extern const CHBTraceInfo trace0898f598 __asm__("d_09d06c48");
extern const char msgA0898f598[] __asm__("s_09700a34");
extern const char msgB0898f598[] __asm__("s_09700a50");
extern const char msgC0898f598[] __asm__("s_09700a98");

class CSms22M {
public:
    int f0898f598(const int *a) __asm__("FUN_0898f598");

private:
    char m_0[44];
    char *m_2c;
};

int CSms22M::f0898f598(const int *a)
{
    CHBTrace trace(&trace0898f598);
    trace.info(msgA0898f598, *a);
    int r = 4;
    switch (*a) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 12;
        break;
    case 2:
    case 5:
        r = 2;
        break;
    case 3:
    case 4:
    case 6:
        r = 7;
        break;
    case 7:
        r = 0;
        break;
    }
    Sub22M *s = (Sub22M *)(m_2c + 108);
    if (s->m_4 == 3) {
        if (r != 0) {
            trace.info(msgB0898f598, r);
            r = 2;
        }
    }
    trace.info(msgC0898f598, r);
    return r;
}
