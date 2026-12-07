/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const char sA0890ed5c[] __asm__("s_096c4cc4");
extern const char sB0890ed5c[] __asm__("s_096c4d48");
void fin0890ed5c(char *) __asm__("FUN_0890e76c");

extern const CHBTraceInfo i0890ed5c __asm__("d_09d03a84");

void f0890ed5c(char *self) __asm__("FUN_0890ed5c");
void f0890ed5c(char *self)
{
    CHBTrace t(&i0890ed5c);
    unsigned short mask = 1;
    unsigned char i = 0;
    do {
        if (t.isEnabled(8))
            t.info(sA0890ed5c, i);
        if (*(unsigned short *)(self + 0x86) & mask) {
            if (t.isEnabled(8))
                t.info(sB0890ed5c);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            int v1;
            long long v2;
            int v4;
            v1 = 3;
            v2 = 0x100050 + i;
            v4 = 0;
            (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, &v2, &v4);
        }
        i++;
        mask += mask;
    } while (i <= 14);
    *(short *)(self + 0x86) = 0;
    fin0890ed5c(self);
}

extern const CHBTraceInfo i0890ee30 __asm__("d_09d03a78");

void f0890ee30(char *self) __asm__("FUN_0890ee30");
void f0890ee30(char *self)
{
    CHBTrace t(&i0890ee30);
    unsigned char mask = 1;
    unsigned char i = 0;
    do {
        if (t.isEnabled(8))
            t.info(sA0890ed5c, i);
        if (*(unsigned char *)(self + 0x81) & mask) {
            if (t.isEnabled(8))
                t.info(sB0890ed5c);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            int v1;
            long long v2;
            int v4;
            v1 = 3;
            v2 = 0x100040 + i;
            v4 = 0;
            (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, &v2, &v4);
        }
        i++;
        mask += mask;
    } while (i <= 6);
    *(unsigned char *)(self + 0x81) = 0;
    fin0890ed5c(self);
}

extern const CHBTraceInfo i0890ef04 __asm__("d_09d03a6c");

void f0890ef04(char *self) __asm__("FUN_0890ef04");
void f0890ef04(char *self)
{
    CHBTrace t(&i0890ef04);
    unsigned char mask = 1;
    unsigned char i = 0;
    do {
        if (t.isEnabled(8))
            t.info(sA0890ed5c, i);
        if (*(unsigned char *)(self + 126) & mask) {
            if (t.isEnabled(8))
                t.info(sB0890ed5c);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            int v1;
            long long v2;
            int v4;
            v1 = 3;
            v2 = 0x100030 + i;
            v4 = 0;
            (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, &v2, &v4);
        }
        i++;
        mask += mask;
    } while (i <= 6);
    *(unsigned char *)(self + 126) = 0;
    fin0890ed5c(self);
}

extern const CHBTraceInfo i0890efdc __asm__("d_09d03a60");

void f0890efdc(char *self) __asm__("FUN_0890efdc");
void f0890efdc(char *self)
{
    CHBTrace t(&i0890efdc);
    unsigned mask = 1;
    unsigned char i = 0;
    do {
        if (t.isEnabled(8))
            t.info(sA0890ed5c, i);
        if (mask & *(unsigned *)(self + 64 + 56)) {
            if (t.isEnabled(8))
                t.info(sB0890ed5c);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            int v1;
            long long v2;
            int v4;
            v1 = 3;
            v2 = 0x100010 + i;
            v4 = 0;
            (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, &v2, &v4);
        }
        i++;
        mask += mask;
    } while (i <= 31);
    *(unsigned *)(self + 64 + 56) = 0;
    fin0890ed5c(self);
}
