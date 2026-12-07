/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08780eb8 __asm__("d_09cf8654");
extern const char fmt08780eb8a[] __asm__("s_095ee340");
extern const char fmt08780eb8b[] __asm__("s_095ee384");
extern const char fmt08780eb8c[] __asm__("s_095ee394");
extern const char fmt08780eb8d[] __asm__("s_095ee3a4");
extern const char fmt08780eb8e[] __asm__("s_095ee3c4");
extern const char fmt08780eb8f[] __asm__("s_095ee40c");
extern const char file08780eb8[] __asm__("s_095ec690");
extern const char msg08780eb8[] __asm__("s_095ee444");
void err08780eb8(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");
void act08780eb8(void *self) __asm__("FUN_08780c74");

void f08780eb8(char *self, const int *p) __asm__("FUN_08780eb8");

void f08780eb8(char *self, const int *p)
{
    CHBTrace trace(&trace08780eb8);
    int a = p[6];
    int b = p[7];
    trace.info(fmt08780eb8a, b, a);
    switch (a) {
    case 0x202:
        switch (b) {
        case 0xc0000002: {
            int *sp = (int *)(*(char **)(self + 0x7d4) + 108);
            switch (*sp) {
            case 4:
            case 6:
                trace.info(fmt08780eb8b);
                break;
            case 5:
                trace.info(fmt08780eb8c);
                break;
            }
            break;
        }
        case 0xc0000005: {
            int *vp = (int *)(*(char **)(self + 0x7d4) + 120);
            int v = *vp;
            trace.info(fmt08780eb8d, v);
            int c = (v == 0) | (v == 2);
            if (c) {
                trace.info(fmt08780eb8e);
                act08780eb8(self);
            }
            break;
        }
        default:
            trace.info(fmt08780eb8f, b);
            break;
        }
        break;
    case 0x203:
        break;
    default:
        err08780eb8(0xbf1, file08780eb8, msg08780eb8);
        break;
    }
}
