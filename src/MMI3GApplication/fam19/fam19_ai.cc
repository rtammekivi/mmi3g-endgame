/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R08268088 {
    int v;
    R08268088(const R08268088 &);
};
void *get08268088(void *) __asm__("FUN_08267cfc");
R08268088 mk08268088(void *) __asm__("FUN_08268040");
R08268088 f08268088(void *self) __asm__("FUN_08268088");
R08268088 f08268088(void *self)
{
    return mk08268088(get08268088(self));
}
