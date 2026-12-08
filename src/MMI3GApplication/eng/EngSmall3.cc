/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBString.h"

void f08923084(int, char *) __asm__("FUN_085f3610");
void g08923084(char *s) __asm__("FUN_08923084");
void g08923084(char *s)
{
    char *p = s + 64;
    char *q = s + 100;
    f08923084(*(int *)(p + 52), q);
    f08923084(*(int *)(p + 56), q);
    f08923084(*(int *)(p + 60), q);
}

void g08920f58(void *, int *in, int *out) __asm__("FUN_08920f58");
void g08920f58(void *, int *in, int *out)
{
    switch (*in) {
    case 0: *out = 0; break;
    case 1: *out = 1; break;
    case 2: *out = 2; break;
    case 3: *out = 3; break;
    default: *out = -1; break;
    }
}

struct S089280f8 { char pad[20]; char *a, *b; };
void g089280f8(S089280f8 *s) __asm__("FUN_089280f8");
void g089280f8(S089280f8 *s)
{
    char *v = hbEmptyString;
    s->a = v;
    s->b = v;
}

void r0891f478(void *, char *) __asm__("FUN_091bdbe0");
void g0891f478(char *s) __asm__("FUN_0891f478");
void g0891f478(char *s)
{
    void *p = *(void **)(s + 64 + 52);
    if (p)
        r0891f478(p, s + 100);
}

struct E08918154 { char pad[116]; void *p[1]; };
void rel08918154(void *, int, int) __asm__("FUN_08094afc");
void g08918154(E08918154 *s, int i, int b) __asm__("FUN_08918154");
void g08918154(E08918154 *s, int i, int b)
{
    void *p = s->p[i];
    int c = (p != 0) & (b != 0);
    if (c)
        rel08918154(p, b, -1);
}
