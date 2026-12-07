/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct P089b1e5c {
    int m_0;
    int m_4;
};
extern const CHBTraceInfo ti089b1e5c __asm__("d_09d0852c");
extern const char fd089b1e5c[] __asm__("s_097159f4");
extern const char fa089b1e5c[] __asm__("s_09715a04");
extern const char fb089b1e5c[] __asm__("s_09715a44");
extern const char fw089b1e5c[] __asm__("s_09715a88");
void ga089b1e5c(char *, char *) __asm__("FUN_089b1d38");
void gb089b1e5c(char *, char *) __asm__("FUN_089b1c18");
void f089b1e5c(char *self, char *m) __asm__("FUN_089b1e5c");

void f089b1e5c(char *self, char *m)
{
    CHBTrace t(&ti089b1e5c);
    P089b1e5c *p = (P089b1e5c *)(*(char **)(self + 0x374) + 0x98);
    if (*(long long *)p == 0x203b2) {
        if (t.isEnabled(64))
            t.debug(fd089b1e5c, *(int *)(m + 28));
        switch (*(int *)(m + 28)) {
        case 0x80000003:
            t.info(fa089b1e5c);
            ga089b1e5c(self, m);
            break;
        case 0x80000002:
            t.info(fb089b1e5c);
            gb089b1e5c(self, m);
            break;
        default:
            t.warning(fw089b1e5c);
        }
    }
}
