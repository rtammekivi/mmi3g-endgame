/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Ref;
struct Owner {
    char m_0[8];
    int m_8;
    char m_12[8];
    int m_20;
};

Ref *refOf0850a0dc(int v) __asm__("FUN_0850a0dc");
int use08409428(Ref *r, int a) __asm__("FUN_08409428");
int use08508798(Ref *r) __asm__("FUN_08508798");
void use08c6d43a(Ref *r) __asm__("FUN_08c6d43a");
void chain08423b54(Owner *self, int a) __asm__("FUN_08423b54");

void chain08423b54(Owner *self, int a)
{
    use08409428(refOf0850a0dc(self->m_20), a);
    use08508798(refOf0850a0dc(self->m_20));
    use08c6d43a(refOf0850a0dc(self->m_20));
}

extern const CHBTraceInfo trace08424150 __asm__("d_09cdb688");
Ref *refOf0850a1b4(int v) __asm__("FUN_0850a1b4");
void pre0841606c(Owner *self) __asm__("FUN_0841606c");
int use08509d80(Ref *r) __asm__("FUN_08509d80");
int use08c6d43aInt(Ref *r) __asm__("FUN_08c6d43a");
void chain08424150(Owner *self) __asm__("FUN_08424150");

void chain08424150(Owner *self)
{
    CHBTrace trace(&trace08424150);
    pre0841606c(self);
    use08509d80(refOf0850a1b4(self->m_8));
    use08c6d43aInt(refOf0850a1b4(self->m_8));
}
