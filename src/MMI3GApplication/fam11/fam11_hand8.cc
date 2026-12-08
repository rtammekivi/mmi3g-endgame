/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void f0860a544(CHBString *s) __asm__("FUN_0860a544");
void f0860a544(CHBString *s)
{
    s->~CHBString();
}

extern char vt0862659c[] __asm__("d_095a8e14");
void b0862659c(char *) __asm__("FUN_080757a0");
void f0862659c(char *self) __asm__("FUN_0862659c");
void f0862659c(char *self)
{
    *(void **)self = vt0862659c;
    b0862659c(self);
}
