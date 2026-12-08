/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

extern const CHBTraceInfo i088fed84 __asm__("d_09d031f4");
extern const char sA088fed84[] __asm__("s_096b9d2c");
extern int g088fed84 __asm__("d_09a5032c");
char *find088fed84(char *, int) __asm__("FUN_088fe720");

void f088fed84(char *self, long long *a, int b) __asm__("FUN_088fed84");
void f088fed84(char *self, long long *a, int b)
{
    CHBTrace t(&i088fed84);
    t.info(sA088fed84, *a);
    char *o = find088fed84(self, (int)(*a >> 16));
    if (o) {
        (*(void (**)(char *, long long *, int))(*(char **)o + 36))(o, a, b);
    } else {
        t.warning((const char *)g088fed84);
        char *p = *(char **)(self + 20);
        char *vt = *(char **)p + 64;
        int v1 = 1;
        int v2 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 48))(p, &v1, a, &v2);
    }
}
