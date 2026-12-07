/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i08927fcc __asm__("d_09d04444");
extern const char s1_08927fcc[] __asm__("s_096d2d88");
extern const char s2_08927fcc[] __asm__("s_096d2dc4");
extern const char s3_08927fcc[] __asm__("s_096d2e0c");
extern const char s4_08927fcc[] __asm__("s_096d2e54");

void f08927fcc(char *self, char *ev) __asm__("FUN_08927fcc");
void f08927fcc(char *self, char *ev)
{
    CHBTrace t(&i08927fcc);
    t.info(s1_08927fcc);
    unsigned id = *(unsigned *)(ev + 28);
    switch (id) {
    case 0x80000000u:
        t.info(s2_08927fcc);
        break;
    case 0x80000001u: {
        t.info(s3_08927fcc);
        char *p = *(char **)(self + 24);
        char *vt = *(char **)p;
        int a = 1;
        long long b = 0x160014;
        int c = 0;
        (*(void (**)(char *, int *, long long *, int *))(vt + 64 + 24))(p, &a, &b, &c);
        break;
    }
    case 0xc0000000u:
    case 0xc0000001u:
    case 0xc0000002u:
    case 0xc0000003u:
    case 0xc0000004u:
    case 0xc0000005u:
    case 0xc0000006u:
    case 0xc0000007u:
        break;
    default:
        if (t.isEnabled(64))
            t.debug(s4_08927fcc, *(int *)(ev + 28));
    }
}
