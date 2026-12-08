/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9L089b423cC1EPc=0x089b41f4 _ZN9L089b423cD1Ev=0x08474dbc */
#include "CHBTrace.h"

struct L089b423c {
    L089b423c(char *);
    ~L089b423c();
    char *m_0;
    unsigned short m_4;
    char pad[10];
};
extern const CHBTraceInfo ti089b423c __asm__("d_09d085bc");
extern const char fd089b423c[] __asm__("s_09716b54");
void f089b423c(char *self) __asm__("FUN_089b423c");

void f089b423c(char *self)
{
    CHBTrace t(&ti089b423c);
    char *o = *(char **)(self + 0x36c);
    int s = *(int *)(o + 0x258);
    L089b423c x(o + 0x1c4);
    if (s == 2) {
        if (t.isEnabled(64))
            t.debug(fd089b423c, x.m_0 + 17, x.m_4);
        (*(void (**)(char *, L089b423c *))(*(char **)self + 64 + 36))(self, &x);
        (*(void (**)(char *, unsigned short))(*(char **)self + 64 + 40))(self, x.m_4);
    }
}
