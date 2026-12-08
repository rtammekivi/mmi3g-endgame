/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*Send5)(char *, int *, long long *, int *, int *);

extern const CHBTraceInfo t0892c8b8 __asm__("d_09d04558");
extern const char w0892c8b8[] __asm__("s_096d5ac0");
extern int g0892c8b8 __asm__("d_09a50360");
int *at0892c880(char *, int) __asm__("FUN_0892c880");
int h0892c8b8(char *, int) __asm__("FUN_0892bf80");

void f0892c8b8(char *self, long long *a) __asm__("FUN_0892c8b8");

void f0892c8b8(char *self, long long *a)
{
    CHBTrace trace(&t0892c8b8);
    int *s = (int *)self;
    int res = 0;
    int i;
    s[16] = 0;
    char **c = (char **)(self + 124);
    if (c[2] && c[3]) {
        __asm__("" : "+r"(c));
        switch (*a) {
    case 0x110027:
    {
        char *o = c[2];
        s[15] = *(int *)(o + 0x1e4);
        res = *(unsigned char *)(o + 102);
        break;
    }
    case 0x110028:
    {
        char *o = c[2];
        s[15] = *(int *)(o + 0x1e4);
        res = *(unsigned short *)(o + 100);
        break;
    }
    case 0x11002a:
    {
        char *o = c[2];
        s[15] = *(int *)(o + 0x1e8);
        int *q = (int *)(o + 116);
        res = q[4];
        break;
    }
    case 0x11002c:
    {
        register char *o __asm__("r2") = c[2];
        s[15] = *(int *)(o + 0x1f0);
        register int k __asm__("r0") = 180;
        res = *(int *)(o + k);
        break;
    }
    case 0x110007:
    case 0x110026:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x190);
        int *q = (int *)(o + 100);
        res = *q == 2;
        break;
    }
    case 0x110008:
    {
        register char *o __asm__("r2") = c[2];
        s[15] = *(int *)(o + 0x1f0);
        register int k __asm__("r0") = 180;
        res = *(unsigned *)(o + k) > 1000000;
        break;
    }
    case 0x110009:
    {
        register char *o __asm__("r2") = c[2];
        s[15] = *(int *)(o + 0x1f0);
        register int k __asm__("r0") = 180;
        res = *(int *)(o + k);
        break;
    }
    case 0x110030:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x18c);
        res = *(unsigned char *)(o + 111);
        break;
    }
    case 0x110000:
    {
        register char *o __asm__("r2") = c[2];
        s[15] = *(int *)(o + 0x1f0);
        register int k __asm__("r0") = 180;
        res = *(int *)(o + k);
        break;
    }
    found:
        res = i;
        break;
    case 0x110001:
    {
        register char *o __asm__("r2") = c[2];
        s[15] = *(int *)(o + 0x204);
        s[15] = *(int *)(o + 0x1f0);
        register int k __asm__("r0") = 0xb4;
        int v = *(int *)(o + k);
        char *l = o + 0x16c;
        i = 0;
        while (i < *(int *)l) {
            if (v == *at0892c880(l, i))
                goto found;
            i++;
        }
        res = 0xff;
        break;
    }
    case 0x110003:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x198);
        res = *(unsigned char *)(o + 128);
        break;
    }
    case 0x110004:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x19c);
        res = *(unsigned char *)(o + 129);
        break;
    }
    case 0x110005:
    {
        char *o = c[2];
        s[15] = *(int *)(o + 0x204);
        res = *(int *)(o + 0x16c);
        break;
    }
    case 0x110031:
    {
        char *o = c[2];
        s[15] = *(int *)(o + 0x218);
        int v = *(int *)(o + 0x19c);
        switch (v) {
        case 2:
            res = 1;
            break;
        case 3:
            res = 2;
            break;
        default:
            res = 0;
        }
        break;
    }
    case 0x110033:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x180);
        res = *(int *)(o + 0xc0) != 0;
        break;
    }
    case 0x110034:
    {
        char *o = c[2];
        s[15] = *(int *)(o + 0x214);
        res = *(int *)(o + 0x198) != 0;
        break;
    }
    case 0x110035:
        res = 0;
        break;
    case 0x110037:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1ac);
        int v = *(int *)(o + 0xc4);
        switch (v) {
        case 3:
            res = 1;
            break;
        case 2:
            res = v;
            break;
        default:
            res = 0;
        }
        break;
    }
    case 0x110038:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1b0);
        res = *(int *)(o + 0xd0) != 0;
        break;
    }
    case 0x11003b:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x174);
        res = *(int *)(o + 0xc8);
        break;
    }
    case 0x11003c:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x174);
        res = *(unsigned char *)(o + 204);
        break;
    }
    case 0x11003d:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x174);
        res = *(unsigned char *)(o + 205);
        break;
    }
    case 0x11003e:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x174);
        res = *(unsigned char *)(o + 206);
        break;
    }
    case 0x11003f:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x174);
        res = *(unsigned char *)(o + 207);
        break;
    }
    case 0x110048:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1c0);
        res = *(char *)(o + 0x13c) != 1;
        break;
    }
    case 0x110049:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1a4);
        res = *(unsigned char *)(o + 136);
        break;
    }
    case 0x11004a:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1a4);
        res = *(unsigned char *)(o + 137);
        break;
    }
    case 0x11004b:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1a4);
        res = *(unsigned char *)(o + 138);
        break;
    }
    case 0x11004c:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1a4);
        res = *(unsigned char *)(o + 139);
        break;
    }
    case 0x11004d:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1a4);
        res = *(unsigned char *)(o + 140);
        break;
    }
    case 0x11004e:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1a4);
        unsigned t = *(unsigned short *)(o + 0x8e) / 500;
        res = (unsigned short)t;
        break;
    }
    case 0x11004f:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1a4);
        res = (unsigned short)(*(unsigned short *)(o + 0x90) / 50);
        break;
    }
    case 0x110050:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x1a4);
        res = (unsigned short)(*(unsigned short *)(o + 0x92) / 50);
        break;
    }
    case 0x110051:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x188);
        res = *(unsigned char *)(o + 148);
        break;
    }
    case 0x110052:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x188);
        res = *(unsigned char *)(o + 149);
        break;
    }
    case 0x110053:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x188);
        res = *(unsigned char *)(o + 150);
        break;
    }
    case 0x110054:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x188);
        res = *(unsigned char *)(o + 151);
        break;
    }
    case 0x110055:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x188);
        res = *(unsigned char *)(o + 152);
        break;
    }
    case 0x110056:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x188);
        res = *(unsigned char *)(o + 153);
        break;
    }
    case 0x110057:
    {
        char *o = c[3];
        s[15] = *(int *)(o + 0x188);
        res = *(unsigned char *)(o + 154);
        break;
    }
    case 0x110058:
    case 0x110059:
    case 0x11005a:
    case 0x11005b:
    case 0x11005c:
    case 0x11005d:
    case 0x11005e:
    case 0x11005f:
    case 0x110060:
        res = h0892c8b8(self, (int)*a);
        break;
        default:
            trace.warning(w0892c8b8, g0892c8b8);
            s[16] = 2;
            break;
        }
    } else {
        s[16] = 6;
    }
    char *p = *(char **)(self + 4);
    char *vt = *(char **)p + 64;
    int one = 1;
    int *st = s + 16;
    (*(Send5 *)(vt + 28))(p, &one, a, &res, st);
    __asm__ volatile("" : : "r"(self));
}
