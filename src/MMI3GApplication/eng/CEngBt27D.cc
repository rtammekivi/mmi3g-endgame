/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo i08900488 __asm__("d_09d03398");
extern const char m1_08900488[] __asm__("s_096bae18");
extern const char m2_08900488[] __asm__("s_096bae5c");
extern const char m3_08900488[] __asm__("s_096bae94");
int get08900488(char *, const int *, const long long *, CHBString *) __asm__("FUN_089003a4");

typedef void (*Send08900488)(char *, const int *, const long long *, CHBString *, int *);

void f08900488(char *self, const int *a, const long long *b) __asm__("FUN_08900488");
void f08900488(char *self, const int *a, const long long *b)
{
    CHBTrace t(&i08900488);
    int w1, w2;
    t.info(m1_08900488, *a, *b);
    CHBString s;
    if (get08900488(self, a, b, &s)) {
        if (t.isEnabled(64))
            t.debug(m2_08900488, s.c_str());
        char *o = *(char **)(self + 20);
        char *vt = *(char **)o + 64;
        w1 = 0;
        ((Send08900488)(*(int *)(vt + 44)))(o, a, b, &s, &w1);
    } else {
        t.warning(m3_08900488, *a, *b);
        char *o = *(char **)(self + 20);
        char *vt = *(char **)o + 64;
        w2 = 2;
        ((Send08900488)(*(int *)(vt + 44)))(o, a, b, &s, &w2);
    }
}
