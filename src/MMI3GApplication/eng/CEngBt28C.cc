/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void sc28S(int *, const char *) __asm__("FUN_08078040");
void sd28S(int *) __asm__("FUN_08077774");
void ac28S(int *) __asm__("FUN_08099b5c");
void ad28S(int *) __asm__("FUN_080728e0");
void bc28S(int *) __asm__("FUN_0835cd10");
void bd28S(int *) __asm__("FUN_0835cd58");
int cmp28S(int, int) __asm__("FUN_080949b0");
typedef void (*Send3)(char *, int *, int *, int *, int *);
typedef void (*Send2)(char *, int *, int *, int *);

extern const CHBTraceInfo i089076dc __asm__("d_09d036b8");
extern const char m1089076dc[] __asm__("s_096bf8a8");
extern const char m2089076dc[] __asm__("s_096bf8e0");
extern const char m3089076dc[] __asm__("s_096bf8ec");
void p089076dc(char *) __asm__("FUN_08905b9c");
void q089076dc(char *) __asm__("FUN_08905970");
void r089076dc(char *) __asm__("FUN_08907260");

void f089076dc(char *self, char *a) __asm__("FUN_089076dc");
void f089076dc(char *self, char *a)
{
    CHBTrace t(&i089076dc);
    struct {
        int os[1];
        int ob[4];
    } o_;
    int g1[3];
    int a2, b2;
    int g3[2];
    int a4, b4;
    int e5, f5;
    int a6, b6;
    int e7, f7;
    int a8, b8;
    if (cmp28S(*(int *)(a + 20), ((int *)(self + 124))[2])) {
        t.info(m1089076dc);
        p089076dc(self);
        switch (((int *)(self + 64))[1]) {
        case 1: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            g1[1] = 3;
            g1[2] = 0x7fffffff;
            g1[0] = 8;
            ((Send3)(*(int *)(vt + 28)))(o, &g1[1], (int *)(self + 60), &g1[2], &g1[0]);
            break;
        }
        case 2: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a2 = 3;
            b2 = 8;
            ((Send2)(*(int *)(vt + 24)))(o, &a2, (int *)(self + 60), &b2);
            break;
        }
        case 3: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            g3[1] = 3;
            ((Send3)(*(int *)(vt + 44)))(o, &g3[1], (int *)(self + 60), (sc28S(o_.os, m2089076dc), g3[0] = 8, o_.os), &g3[0]);
            sd28S(o_.os);
            break;
        }
        case 4: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a4 = 3;
            b4 = 8;
            ((Send2)(*(int *)(vt + 40)))(o, &a4, (int *)(self + 60), &b4);
            break;
        }
        case 5: {
            bc28S(o_.ob);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            f5 = 3;
            e5 = 8;
            ((Send3)(*(int *)(vt + 36)))(o, &f5, (int *)(self + 60), o_.ob, &e5);
            bd28S(o_.ob);
            break;
        }
        case 6: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a6 = 3;
            b6 = 8;
            ((Send2)(*(int *)(vt + 32)))(o, &a6, (int *)(self + 60), &b6);
            break;
        }
        case 7: {
            ac28S(o_.os);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            f7 = 3;
            register int *pe __asm__("r2") = &e7;
            *pe = 8;
            ((Send3)(*(int *)(vt + 52)))(o, &f7, (int *)(self + 60), o_.os, pe);
            ad28S(o_.os);
            break;
        }
        case 8: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a8 = 3;
            b8 = 8;
            ((Send2)(*(int *)(vt + 48)))(o, &a8, (int *)(self + 60), &b8);
            break;
        }
        default:
            t.error(m3089076dc);
        }
        q089076dc(self);
        r089076dc(self);
    }
}

extern const CHBTraceInfo i08909454 __asm__("d_09d037cc");
extern const char m108909454[] __asm__("s_096c0914");
extern const char m208909454[] __asm__("s_096c094c");
extern const char m308909454[] __asm__("s_096c0958");
void p08909454(char *) __asm__("FUN_089080fc");
void q08909454(char *) __asm__("FUN_08907e54");
void r08909454(char *) __asm__("FUN_08908fe0");

void f08909454(char *self, char *a) __asm__("FUN_08909454");
void f08909454(char *self, char *a)
{
    CHBTrace t(&i08909454);
    struct {
        int os[1];
        int ob[4];
    } o_;
    int g1[3];
    int a2, b2;
    int g3[2];
    int a4, b4;
    int e5, f5;
    int a6, b6;
    int e7, f7;
    int a8, b8;
    if (cmp28S(*(int *)(a + 20), ((int *)(self + 124))[2])) {
        t.info(m108909454);
        p08909454(self);
        switch (((int *)(self + 64))[1]) {
        case 1: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            g1[1] = 3;
            g1[2] = 0x7fffffff;
            g1[0] = 8;
            ((Send3)(*(int *)(vt + 28)))(o, &g1[1], (int *)(self + 60), &g1[2], &g1[0]);
            break;
        }
        case 2: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a2 = 3;
            b2 = 8;
            ((Send2)(*(int *)(vt + 24)))(o, &a2, (int *)(self + 60), &b2);
            break;
        }
        case 3: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            g3[1] = 3;
            ((Send3)(*(int *)(vt + 44)))(o, &g3[1], (int *)(self + 60), (sc28S(o_.os, m208909454), g3[0] = 8, o_.os), &g3[0]);
            sd28S(o_.os);
            break;
        }
        case 4: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a4 = 3;
            b4 = 8;
            ((Send2)(*(int *)(vt + 40)))(o, &a4, (int *)(self + 60), &b4);
            break;
        }
        case 5: {
            bc28S(o_.ob);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            f5 = 3;
            e5 = 8;
            ((Send3)(*(int *)(vt + 36)))(o, &f5, (int *)(self + 60), o_.ob, &e5);
            bd28S(o_.ob);
            break;
        }
        case 6: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a6 = 3;
            b6 = 8;
            ((Send2)(*(int *)(vt + 32)))(o, &a6, (int *)(self + 60), &b6);
            break;
        }
        case 7: {
            ac28S(o_.os);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            f7 = 3;
            register int *pe __asm__("r2") = &e7;
            *pe = 8;
            ((Send3)(*(int *)(vt + 52)))(o, &f7, (int *)(self + 60), o_.os, pe);
            ad28S(o_.os);
            break;
        }
        case 8: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a8 = 3;
            b8 = 8;
            ((Send2)(*(int *)(vt + 48)))(o, &a8, (int *)(self + 60), &b8);
            break;
        }
        default:
            t.error(m308909454);
        }
        q08909454(self);
        r08909454(self);
    }
}

extern const CHBTraceInfo i0890bae4 __asm__("d_09d038d4");
extern const char m10890bae4[] __asm__("s_096c287c");
extern const char m20890bae4[] __asm__("s_096c28cc");
extern const char m30890bae4[] __asm__("s_096c28d8");
void p0890bae4(char *) __asm__("FUN_08909d88");
void q0890bae4(char *) __asm__("FUN_08909b60");
void r0890bae4(char *) __asm__("FUN_0890b37c");

void f0890bae4(char *self, char *a) __asm__("FUN_0890bae4");
void f0890bae4(char *self, char *a)
{
    CHBTrace t(&i0890bae4);
    struct {
        int os[1];
        int ob[4];
    } o_;
    int g1[3];
    int a2, b2;
    int g3[2];
    int a4, b4;
    int e5, f5;
    int a6, b6;
    int e7, f7;
    int a8, b8;
    if (cmp28S(*(int *)(a + 20), ((int *)(self + 124))[2])) {
        t.warning(m10890bae4);
        p0890bae4(self);
        switch (((int *)(self + 64))[1]) {
        case 1: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            g1[1] = 3;
            g1[2] = 0x7fffffff;
            g1[0] = 8;
            ((Send3)(*(int *)(vt + 28)))(o, &g1[1], (int *)(self + 60), &g1[2], &g1[0]);
            break;
        }
        case 2: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a2 = 3;
            b2 = 8;
            ((Send2)(*(int *)(vt + 24)))(o, &a2, (int *)(self + 60), &b2);
            break;
        }
        case 3: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            g3[1] = 3;
            ((Send3)(*(int *)(vt + 44)))(o, &g3[1], (int *)(self + 60), (sc28S(o_.os, m20890bae4), g3[0] = 8, o_.os), &g3[0]);
            sd28S(o_.os);
            break;
        }
        case 4: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a4 = 3;
            b4 = 8;
            ((Send2)(*(int *)(vt + 40)))(o, &a4, (int *)(self + 60), &b4);
            break;
        }
        case 5: {
            bc28S(o_.ob);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            f5 = 3;
            e5 = 8;
            ((Send3)(*(int *)(vt + 36)))(o, &f5, (int *)(self + 60), o_.ob, &e5);
            bd28S(o_.ob);
            break;
        }
        case 6: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a6 = 3;
            b6 = 8;
            ((Send2)(*(int *)(vt + 32)))(o, &a6, (int *)(self + 60), &b6);
            break;
        }
        case 7: {
            ac28S(o_.os);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            f7 = 3;
            register int *pe __asm__("r2") = &e7;
            *pe = 8;
            ((Send3)(*(int *)(vt + 52)))(o, &f7, (int *)(self + 60), o_.os, pe);
            ad28S(o_.os);
            break;
        }
        case 8: {
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            a8 = 3;
            b8 = 8;
            ((Send2)(*(int *)(vt + 48)))(o, &a8, (int *)(self + 60), &b8);
            break;
        }
        default:
            t.error(m30890bae4);
        }
        q0890bae4(self);
        r0890bae4(self);
    }
}

