/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
extern const CHBTraceInfo ti08545380 __asm__("d_09cdfe58");
extern const char s108545380[] __asm__("s_09555120");
extern const char s208545380[] __asm__("s_09555168");
int find08545380(char *, const unsigned char *) __asm__("FUN_0854516c");
int get08545380(char *, int, int) __asm__("FUN_08544810");
int f08545380(char *self, unsigned char key) __asm__("FUN_08545380");
int f08545380(char *self, unsigned char key)
{
    CHBTrace trace(&ti08545380);
    int r = -1;
    int i = find08545380(self + 20, &key);
    if (i != -1) {
        r = get08545380(self, i, 2);
        if (r == -1)
            trace.warning(s108545380, key);
    } else {
        trace.warning(s208545380, key);
    }
    return r;
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti08545414 __asm__("d_09cdfe58");
extern const char s108545414[] __asm__("s_095551ac");
extern const char s208545414[] __asm__("s_095551f4");
int find08545414(char *, const unsigned char *) __asm__("FUN_0854516c");
int get08545414(char *, int, int) __asm__("FUN_08544810");
int f08545414(char *self, unsigned char key) __asm__("FUN_08545414");
int f08545414(char *self, unsigned char key)
{
    CHBTrace trace(&ti08545414);
    int r = -1;
    int i = find08545414(self + 20, &key);
    if (i != -1) {
        r = get08545414(self, i, 1);
        if (r == -1)
            trace.warning(s108545414, key);
    } else {
        trace.warning(s208545414, key);
    }
    return r;
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti085454a8 __asm__("d_09cdfe58");
extern const char s1085454a8[] __asm__("s_09555238");
extern const char s2085454a8[] __asm__("s_09555280");
int find085454a8(char *, const unsigned char *) __asm__("FUN_0854516c");
int get085454a8(char *, int, int) __asm__("FUN_08544810");
int f085454a8(char *self, unsigned char key) __asm__("FUN_085454a8");
int f085454a8(char *self, unsigned char key)
{
    CHBTrace trace(&ti085454a8);
    int r = -1;
    int i = find085454a8(self + 20, &key);
    if (i != -1) {
        r = get085454a8(self, i, 0);
        if (r == -1)
            trace.warning(s1085454a8, key);
    } else {
        trace.warning(s2085454a8, key);
    }
    return r;
}
