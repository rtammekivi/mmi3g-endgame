/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1WD1Ev=0x08609ae0 _ZN1LC1Ev=0x086e4808 _ZN1LD1Ev=0x086e5bfc */
#include "CHBString.h"

struct W {
    ~W();
    char m_[12];
};

struct L {
    L();
    ~L();
    char m_[160];
};


void a0860c12c(char *self) __asm__("FUN_0860c12c");
W make0860a170(char *self) __asm__("FUN_0860a170");
int run086e4618(L *l, W *w) __asm__("FUN_086e4618");
void f0860c4cc(char *self) __asm__("FUN_0860c4cc");

void f0860c4cc(char *self)
{
    a0860c12c(self);
    L l;
    W w = make0860a170(self);
    run086e4618(&l, &w);
}
