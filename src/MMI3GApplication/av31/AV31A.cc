/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0842b0b8 __asm__("d_09cdbef0");
extern const char k1_0842b0b8[] __asm__("s_09511529");
extern const char k2_0842b0b8[] __asm__("s_09511528");
extern const char fmt1_0842b0b8[] __asm__("s_09512074");
extern const char fmt2_0842b0b8[] __asm__("s_095120cc");
void lctor0842b0b8(char *) __asm__("FUN_08429bd8");
void conf0842b0b8(char *, const char *, const char *, char *) __asm__("FUN_0842af60");
char **at0842b0b8(char *, int) __asm__("FUN_0805f3e4");
char *find0842b0b8(char *, char *) __asm__("FUN_08429ee4");
void fix0842b0b8(char *, char *) __asm__("FUN_08436990");
void fin1_0842b0b8(char *) __asm__("FUN_0842a274");
void fin2_0842b0b8(char *) __asm__("FUN_0842a64c");
void ldtor0842b0b8(char *) __asm__("FUN_0805f374");

void f0842b0b8(char *self) __asm__("FUN_0842b0b8");
void f0842b0b8(char *self)
{
    CHBTrace t(&ti0842b0b8);
    char l[16];
    lctor0842b0b8(l);
    conf0842b0b8(self, k1_0842b0b8, k2_0842b0b8, l);
    for (int i = 0; i < *(int *)l; i++) {
        if (*at0842b0b8(l, i)) {
            char *o = find0842b0b8(self, *at0842b0b8(l, i) + 5);
            if (o)
                fix0842b0b8(o, *at0842b0b8(l, i));
            else {
                unsigned char a = (*at0842b0b8(l, i))[4];
                t.warning(fmt1_0842b0b8, a, (unsigned char)(*at0842b0b8(l, i))[5]);
            }
        } else
            t.warning(fmt2_0842b0b8);
    }
    fin1_0842b0b8(self);
    fin2_0842b0b8(self);
    ldtor0842b0b8(l);
}

extern const CHBTraceInfo ti0842b1d0 __asm__("d_09cdbef0");
extern const char fmt1_0842b1d0[] __asm__("s_09512118");
extern const char fmt2_0842b1d0[] __asm__("s_09512154");
int nm0842b1d0(int) __asm__("FUN_08429718");
void lctor0842b1d0(char *) __asm__("FUN_08429bd8");
void conf0842b1d0(char *, char *, char *, char *) __asm__("FUN_0842af60");
char **at0842b1d0(char *, int) __asm__("FUN_0805f3e4");
void pre0842b1d0(char *, int) __asm__("FUN_08435728");
char *find0842b1d0(char *, char *) __asm__("FUN_08429ee4");
int set0842b1d0(char *, char *, int *, int) __asm__("FUN_08436094");
void ldtor0842b1d0(char *) __asm__("FUN_0805f374");
typedef void (*Fn0842b1d0)(char *, char *, char *, int *);

void f0842b1d0(char *self, char *p, char *q, int x) __asm__("FUN_0842b1d0");
void f0842b1d0(char *self, char *p, char *q, int x)
{
    CHBTrace t(&ti0842b1d0);
    t.info(fmt1_0842b1d0, (unsigned char)*p, (unsigned char)*q, nm0842b1d0(x));
    if (*p && *q) {
        char l[16];
        lctor0842b1d0(l);
        conf0842b1d0(self, p, q, l);
        for (int i = 0; i < *(int *)l; i++) {
            pre0842b1d0(*at0842b1d0(l, i), x);
            char *o = find0842b1d0(self, *at0842b1d0(l, i) + 5);
            if (o) {
                char *e = *at0842b1d0(l, i);
                int v = 8;
                set0842b1d0(o, e, &v, 1);
            }
        }
        ldtor0842b1d0(l);
    } else {
        t.error(fmt2_0842b1d0);
        char *m = *(char **)(self + 16);
        char *vt = *(char **)m;
        int one = 1;
        (*(Fn0842b1d0 *)(vt + 124 + 12))(m, p, q, &one);
    }
}

extern const CHBTraceInfo ti0842e230 __asm__("d_09cdbf08");
extern const char fmt1_0842e230[] __asm__("s_09512cc4");
extern const char fmt2_0842e230[] __asm__("s_09512cf8");
extern const char fmt3_0842e230[] __asm__("s_09512d40");
char *g0_0842e230() __asm__("FUN_0842e0b0");
char *g1_0842e230() __asm__("FUN_0842e0c2");
char *g2_0842e230() __asm__("FUN_0842e0d4");
char *g3_0842e230() __asm__("FUN_0842e0e8");
char *g4_0842e230() __asm__("FUN_0842e0fc");
char *g5_0842e230() __asm__("FUN_0842e110");
char *g8_0842e230() __asm__("FUN_0842e124");
int as0842e230(char *, char *) __asm__("FUN_0842d1cc");
const char *nm0842e230(int *) __asm__("FUN_08426b00");

int f0842e230(char *self, int *key, char *dst) __asm__("FUN_0842e230");
int f0842e230(char *self, int *key, char *dst)
{
    int ok = 1;
    CHBTrace t(&ti0842e230);
    t.info(fmt1_0842e230);
    register int c4 __asm__("r4") = *(int *)(self + 4);
    if (c4) {
        switch (*key) {
        case 0:
            as0842e230(dst, g0_0842e230() + 24);
            break;
        case 1:
            as0842e230(dst, g1_0842e230() + 24);
            break;
        case 2:
            as0842e230(dst, g2_0842e230() + 24);
            break;
        case 3:
            as0842e230(dst, g3_0842e230() + 24);
            break;
        case 4:
            as0842e230(dst, g4_0842e230() + 24);
            break;
        case 5:
            as0842e230(dst, g5_0842e230() + 24);
            break;
        case 8:
            as0842e230(dst, g8_0842e230() + 24);
            break;
        default:
            ok = 0;
            t.error(fmt2_0842e230, nm0842e230(key));
            break;
        }
    } else {
        ok = 0;
        t.error(fmt3_0842e230);
    }
    return ok;
}
