/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

extern char vtblDiag[] __asm__("d_09594a14");
void ipodDiagBase(void *self) __asm__("FUN_080757a0");
void ipodDiagDtor(void **self) __asm__("FUN_085e55b4");

void ipodDiagDtor(void **self)
{
    *self = vtblDiag;
    ipodDiagBase(self);
}
