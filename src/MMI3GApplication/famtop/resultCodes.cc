/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo traceB4 __asm__("d_09d835b4");
extern const char sef08[] __asm__("s_099eef08");
int mapResult(void *self, int v) __asm__("FUN_0923ab3c");
int mapResult(void *self, int v)
{
    int rc = 11;
    __asm__("" : "+r"(rc));
    CHBTrace t(&traceB4);
    switch (v) {
    case 0: rc = 0; break;
    case 1: rc = 1; break;
    case 2: rc = 2; break;
    case 3: rc = 3; break;
    case 4: rc = 4; break;
    case 5: rc = 5; break;
    case 6: rc = 6; break;
    case 7: rc = 7; break;
    case 8: rc = 8; break;
    case 9: rc = 9; break;
    case 10: rc = 10; break;
    case 11: rc = 11; break;
    }
    return rc;
}
int getInt(void *h, int *v) __asm__("FUN_0804c118");
struct Res {
    char pad[8];
    void *h;
};
int f0923abc0(Res *self, int *out) __asm__("FUN_0923abc0");
int f0923abc0(Res *self, int *out)
{
    int rc = 0;
    int v = 0;
    CHBTrace t(&traceB4);
    if (out) {
        if (!self->h)
            *out = 9;
        else if (getInt(self->h, &v) == 0) {
            t.error(sef08);
            rc = mapResult(self, 0);
        } else
            *out = mapResult(self, v);
    } else
        rc = 11;
    return rc;
}
