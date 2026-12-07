/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct S0852e0c0 { char *a, *b, *c, *d, *e; };
void g0852e0c0(S0852e0c0 *s) __asm__("FUN_0852e0c0");
void g0852e0c0(S0852e0c0 *s)
{
    char *v = hbEmptyString;
    s->a = v;
    s->b = v;
    s->d = v;
    s->e = v;
}

struct S08538a5c { int a[7]; };
void g08538a5c(S08538a5c *d, S08538a5c *s) __asm__("FUN_08538a5c");
void g08538a5c(S08538a5c *d, S08538a5c *s)
{
    d->a[0] = s->a[0];
    d->a[1] = s->a[1];
    d->a[2] = s->a[2];
    d->a[3] = s->a[3];
    d->a[4] = s->a[4];
    d->a[5] = s->a[5];
    d->a[6] = s->a[6];
}

struct S08539868 { char *a, *b, *c; };
void g08539868(S08539868 *s) __asm__("FUN_08539868");
void g08539868(S08539868 *s)
{
    char *v = hbEmptyString;
    s->a = v;
    s->b = v;
    s->c = v;
}

struct S085399c0 { int a[7]; };
int base085399c0(S085399c0 *, S085399c0 *) __asm__("FUN_0807d6b4");
S085399c0 *g085399c0(S085399c0 *d, S085399c0 *s) __asm__("FUN_085399c0");
S085399c0 *g085399c0(S085399c0 *d, S085399c0 *s)
{
    if (s != d) {
        base085399c0(d, s);
        d->a[6] = s->a[6];
    }
    return d;
}

struct S0853ce98 { long long a, b; int c; };
void g0853ce98(S0853ce98 *s) __asm__("FUN_0853ce98");
void g0853ce98(S0853ce98 *s)
{
    s->a = 0;
    s->b = 0;
    s->c = 0;
}

struct C085347e4 { int a, b, c; char sub[24]; long long d; };
void sub085347e4(void *, const void *) __asm__("FUN_0807d454");
void g085347e4(C085347e4 *d, const C085347e4 *s) __asm__("FUN_085347e4");
void g085347e4(C085347e4 *d, const C085347e4 *s)
{
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    sub085347e4(d->sub, s->sub);
    d->d = s->d;
}

extern int tbl085378a0[] __asm__("d_095532c0");
extern int last085378a0 __asm__("d_095532d4");
void f085378a0(char *, int) __asm__("FUN_08537750");
void g085378a0(char *s) __asm__("FUN_085378a0");
void g085378a0(char *s)
{
    f085378a0(s, last085378a0);
    for (unsigned i = 0; i < 5; i++)
        f085378a0(s, tbl085378a0[i]);
}

struct S08530710 { int a; int m4; int c; int m12; int m16; };
void g08530710(S08530710 *s, int x, int m6, int m7) __asm__("FUN_08530710");
void g08530710(S08530710 *s, int x, int m6, int m7)
{
    int v = s->m4;
    if (v == -1)
        s->m16 = 0;
    else if (s->m12 == 0)
        s->m16 = 4;
    else if (x & m7)
        s->m16 = 3;
    else if (x & m6)
        s->m16 = 2;
    else
        s->m16 = 1;
    if (v < -1)
        s->m4 = -1;
}

typedef void (*Fn0853148c)(char *, char *, int *);
void g0853148c(char *s) __asm__("FUN_0853148c");
void g0853148c(char *s)
{
    int arg = 0;
    char *p = s + 0x1fc;
    if (*(int *)(p + 40) == 0)
        arg = 5;
    else if (*(int *)(p + 44) == 0)
        arg = 2 - (*(int *)(s + 0x254) == 0);
    char *vt = *(char **)s + 124;
    (*(Fn0853148c *)(vt + 8))(s, s + 0x22c, &arg);
}

struct S0853930c { CHBString a, b; long long c, d, e, f; };
S0853930c *g0853930c(S0853930c *d, const S0853930c *s) __asm__("FUN_0853930c");
S0853930c *g0853930c(S0853930c *d, const S0853930c *s)
{
    if (s != d) {
        d->a = s->a;
        d->b = s->b;
        d->c = s->c;
        d->d = s->d;
        d->e = s->e;
        d->f = s->f;
    }
    return d;
}

struct S08539884 { CHBString a, b, c; };
S08539884 *g08539884(S08539884 *d, const S08539884 *s) __asm__("FUN_08539884");
S08539884 *g08539884(S08539884 *d, const S08539884 *s)
{
    if (s != d) {
        d->a = s->a;
        d->b = s->b;
        d->c = s->c;
    }
    return d;
}
