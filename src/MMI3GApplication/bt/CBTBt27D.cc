/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo i088310cc __asm__("d_09cfd070");
extern const char m1_088310cc[] __asm__("s_09660580");
extern const char m2_088310cc[] __asm__("s_096605c8");
extern const char m3_088310cc[] __asm__("s_09660600");
extern const char m4_088310cc[] __asm__("s_09660658");
void g088310cc(char *, char *, char *, char *, char *) __asm__("FUN_086b2b4c");
void h088310cc(char *, int) __asm__("FUN_086b2bd4");

void f088310cc(char *self) __asm__("FUN_088310cc");
void f088310cc(char *self)
{
    CHBTrace t(&i088310cc);
    int *c = (int *)(0x1fc + self);
    if (c[12] == 0) {
        t.error(m1_088310cc);
    } else if (c[13] == 0 && c[14] != 0) {
        t.error(m2_088310cc);
    } else {
        t.info(m3_088310cc);
        g088310cc(self, self + 0x1ec, self + 0x1ec + 16, self + 0x1ec + 32, self + 0x1ec + 48);
        t.info(m4_088310cc);
        h088310cc(self, 0);
    }
}

extern const CHBTraceInfo i08831190 __asm__("d_09cfd058");
extern const char m_08831190[] __asm__("s_096606b8");
void a08831190(char *, int, int) __asm__("FUN_086b2a78");
void b08831190(char *) __asm__("FUN_086b19c4");
void c08831190(int, int, unsigned) __asm__("FUN_0882ffe4");
void d08831190(char *, int) __asm__("FUN_086b1aec");

void f08831190(char *self, unsigned n) __asm__("FUN_08831190");
void f08831190(char *self, unsigned n)
{
    CHBTrace t(&i08831190);
    t.info(m_08831190, n);
    unsigned *p = (unsigned *)(self + 0x1bc);
    register unsigned left __asm__("r2") = p[3];
    p[5] = n;
    if (left < n) {
        register unsigned v __asm__("r5") = p[2];
        v -= left;
        p[2] = v;
        if (p[9] == 1)
            a08831190(self, p[1], 1);
        else
            b08831190(self);
    } else {
        p[3] = left - n;
        p[4] = p[4] - n;
        c08831190(*(int *)(self + 0x150), p[7], n);
        p[7] = p[7] + p[5];
        p[11]++;
        if (p[11] > 12) {
            p[11] = 0;
            p[10]++;
            if (p[10] > 50)
                p[10] = 50;
        }
        d08831190(self, *(char *)(self + 0x1e4));
    }
}

extern const CHBTraceInfo i08830dc0 __asm__("d_09cfd100");
extern const char m_08830dc0[] __asm__("s_096604b8");
extern const char n_08830dc0[] __asm__("s_096604e8");
void a08830dc0(char *, int, int) __asm__("FUN_086b172c");
void b08830dc0(char *, int) __asm__("FUN_086b1aec");
void c08830dc0(char *, int, CHBString *) __asm__("FUN_086b1a6c");
void d08830dc0(int, int) __asm__("FUN_0882fe88");
void e08830dc0(char *, int) __asm__("FUN_086b19c4");

void f08830dc0(char *self, int a, int b) __asm__("FUN_08830dc0");
void f08830dc0(char *self, int a, int b)
{
    CHBTrace t(&i08830dc0);
    int *p = (int *)(0x1bc + self);
    t.info(m_08830dc0, b, a);
    a08830dc0(self, a, b);
    int x = p[9];
    if (x == 0) {
        b08830dc0(self, 0);
        p[6] = b;
        p[3] = x;
        p[4] = b;
        {
            CHBString s(n_08830dc0);
            c08830dc0(self, 0, &s);
        }
        p[8] = 1;
        d08830dc0(*(int *)(self + 0x150), b);
        p[10] = x;
    } else {
        p[9] = 0;
        e08830dc0(self, p[2]);
    }
}

extern const CHBTraceInfo i088301f0 __asm__("d_09cfcfbc");
extern const char m1_088301f0[] __asm__("s_0965f9a4");
extern const char m2_088301f0[] __asm__("s_0965f9e4");
extern const char m3_088301f0[] __asm__("s_0965fa3c");
extern const char m4_088301f0[] __asm__("s_0965fa84");
void a088301f0(char *) __asm__("FUN_086b1b40");
void b088301f0(int, int, int) __asm__("FUN_08094afc");
void c088301f0(char *, const int *) __asm__("FUN_08fbb8d4");

void f088301f0(char *self, const int *a) __asm__("FUN_088301f0");
void f088301f0(char *self, const int *a)
{
    CHBTrace t(&i088301f0);
    int *p = (int *)(self + 64);
    if (a[5] == p[11]) {
        if (p[13] != 1) {
            t.error(m1_088301f0);
            char *o = *(char **)(p + 9);
            p[13] = 0;
            (*(void (**)(char *, int))(*(char **)o + 124 + 36))(o, 0x80);
        } else {
            unsigned *c = (unsigned *)(self + 112);
            __asm__("" : "+r"(c));
            unsigned k = (*c)++;
            if (k > 20) {
                t.error(m2_088301f0);
                char *o = *(char **)(p + 9);
                p[13] = 0;
                (*(void (**)(char *, int))(*(char **)o + 124 + 36))(o, 0x80);
            } else {
                t.info(m3_088301f0);
                a088301f0(*(char **)(p + 9));
                b088301f0(p[11], 0x1388, 1);
            }
        }
    } else {
        t.info(m4_088301f0);
        c088301f0(self, a);
    }
}
