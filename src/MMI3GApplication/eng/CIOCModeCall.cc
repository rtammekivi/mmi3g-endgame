/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct M0891a948 { char pad[20]; int type; };
extern const CHBTraceInfo i0891a948 __asm__("d_09d03e98");
void c0891a948(char *self, M0891a948 *m, int mode) __asm__("FUN_0891a3f4");
void f0891a948(char *self, M0891a948 *m) __asm__("FUN_0891a948");
void f0891a948(char *self, M0891a948 *m)
{
    CHBTrace trace(&i0891a948);
    int mode = 5;
    switch (m->type) {
    case 4:
    case 14:
        mode = 4;
        break;
    case 8:
    case 9:
    case 10:
        mode = 8;
        break;
    default:
        mode = 5;
        break;
    }
    c0891a948(self, m, mode);
}

struct M0891bc80 { char pad[20]; int type; };
extern const CHBTraceInfo i0891bc80 __asm__("d_09d03f4c");
void c0891bc80(char *self, M0891bc80 *m, int mode) __asm__("FUN_0891b814");
void f0891bc80(char *self, M0891bc80 *m) __asm__("FUN_0891bc80");
void f0891bc80(char *self, M0891bc80 *m)
{
    CHBTrace trace(&i0891bc80);
    int mode = 5;
    switch (m->type) {
    case 4:
    case 14:
        mode = 4;
        break;
    case 8:
    case 9:
    case 10:
        mode = 8;
        break;
    default:
        mode = 5;
        break;
    }
    c0891bc80(self, m, mode);
}

struct M0891ef9c { char pad[20]; int type; };
extern const CHBTraceInfo i0891ef9c __asm__("d_09d04144");
void c0891ef9c(char *self, M0891ef9c *m, int mode) __asm__("FUN_0891e770");
void f0891ef9c(char *self, M0891ef9c *m) __asm__("FUN_0891ef9c");
void f0891ef9c(char *self, M0891ef9c *m)
{
    CHBTrace trace(&i0891ef9c);
    int mode = 5;
    switch (m->type) {
    case 4:
    case 14:
        mode = 4;
        break;
    case 8:
    case 9:
    case 10:
        mode = 8;
        break;
    default:
        mode = 5;
        break;
    }
    c0891ef9c(self, m, mode);
}
