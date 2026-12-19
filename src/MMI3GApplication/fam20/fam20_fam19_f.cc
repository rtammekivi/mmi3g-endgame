/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void g1_080728b0(char *) __asm__("FUN_0808489c");
int g2_080728b0(int) __asm__("FUN_0807e760");
void f080728b0(char *self) __asm__("FUN_080728b0");
void f080728b0(char *self)
{
    g1_080728b0(self);
    *(int *)(self + 8) = g2_080728b0(*(int *)(self + 4) << 2);
    *(int *)(self + 12) = 0;
}
