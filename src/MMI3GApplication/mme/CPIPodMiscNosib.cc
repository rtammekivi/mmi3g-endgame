/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
extern char vtblMisc2[] __asm__("d_0961398c");
void staticMisc2() __asm__("FUN_087a4f20");
void baseMisc2(void *self) __asm__("FUN_08f5b1f4");
void dtorMisc2(void **self) __asm__("FUN_087b7cb8");

void dtorMisc2(void **self)
{
    *self = vtblMisc2;
    staticMisc2();
    baseMisc2(self);
}
