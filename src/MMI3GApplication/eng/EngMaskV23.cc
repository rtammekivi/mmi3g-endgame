/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const char sA0890e7c4[] __asm__("s_096c4cc4");
extern const char sB0890e7c4[] __asm__("s_096c4ccc");
extern const char file0890e7c4[] __asm__("s_096c303c");
void fin0890e7c4(char *) __asm__("FUN_0890e76c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo i0890e7c4 __asm__("d_09d03ab4");

void f0890e7c4(char *self, const unsigned char *data) __asm__("FUN_0890e7c4");
void f0890e7c4(char *self, const unsigned char *data)
{
    CHBTrace t(&i0890e7c4);
    if (data == 0)
        hbAssertFailed(0x17b2, file0890e7c4);
    unsigned short value = data[0] | (data[1] << 8);
    *(unsigned short *)(self + 0x82) = value & 0x7fff;
    unsigned short mask = 1;
    unsigned char i = 0;
    do {
        if (t.isEnabled(8))
            t.info(sA0890e7c4, i);
        if (*(unsigned short *)(self + 0x84) & mask) {
            int flag = 0;
            if (value & mask)
                flag = 1;
            if (t.isEnabled(8))
                t.info(sB0890e7c4, flag);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            int v1;
            long long v2;
            int v4;
            v1 = 3;
            v2 = 0x100050 + i;
            v4 = 0;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 28))(o, &v1, &v2, &flag, &v4);
        }
        i++;
        mask += mask;
    } while (i <= 14);
    *(short *)(self + 0x84) = 0;
    fin0890e7c4(self);
}

extern const CHBTraceInfo i0890e8e8 __asm__("d_09d03aa8");

void f0890e8e8(char *self, const unsigned char *data) __asm__("FUN_0890e8e8");
void f0890e8e8(char *self, const unsigned char *data)
{
    CHBTrace t(&i0890e8e8);
    if (data == 0)
        hbAssertFailed(0x178e, file0890e7c4);
    unsigned char value = data[0];
    *(unsigned char *)(self + 0x7f) = value & 0x5f;
    unsigned char mask = 1;
    unsigned char i = 0;
    do {
        if (t.isEnabled(8))
            t.info(sA0890e7c4, i);
        if (*(unsigned char *)(self + 0x80) & mask) {
            int flag = 0;
            if (value & mask)
                flag = 1;
            if (t.isEnabled(8))
                t.info(sB0890e7c4, flag);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            int v1;
            long long v2;
            int v4;
            v1 = 3;
            v2 = 0x100040 + i;
            v4 = 0;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 28))(o, &v1, &v2, &flag, &v4);
        }
        i++;
        mask += mask;
    } while (i <= 6);
    *(unsigned char *)(self + 0x80) = 0;
    fin0890e7c4(self);
}

extern const CHBTraceInfo i0890ea00 __asm__("d_09d03a9c");

void f0890ea00(char *self, const unsigned char *data) __asm__("FUN_0890ea00");
void f0890ea00(char *self, const unsigned char *data)
{
    CHBTrace t(&i0890ea00);
    if (data == 0)
        hbAssertFailed(0x176a, file0890e7c4);
    unsigned int value = data[0];
    *(unsigned char *)(self + 124) = value & 0x7f;
    unsigned char mask = 1;
    unsigned char i = 0;
    do {
        if (t.isEnabled(8))
            t.info(sA0890e7c4, i);
        if (*(unsigned char *)(self + 125) & mask) {
            int flag = 0;
            if (value & mask)
                flag = 1;
            if (t.isEnabled(8))
                t.info(sB0890e7c4, flag);
            char *o = *(char **)(self + 52);
            char *vt = *(char **)o + 64;
            int v1;
            long long v2;
            int v4;
            v1 = 3;
            v2 = 0x100030 + i;
            v4 = 0;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 28))(o, &v1, &v2, &flag, &v4);
        }
        i++;
        mask += mask;
    } while (i <= 6);
    *(unsigned char *)(self + 125) = 0;
    fin0890e7c4(self);
}
