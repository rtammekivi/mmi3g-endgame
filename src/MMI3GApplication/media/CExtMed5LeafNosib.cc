/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls */
extern "C" {
extern char R09592f68[] __asm__("d_09592f68");
void P080753b4(int) __asm__("FUN_080753b4");
void P085f9bc4(int) __asm__("FUN_085f9bc4");
void P0807e414(int) __asm__("FUN_0807e414");
void FUN_085dfa30(int a) {
    *(int *)a = (int)R09592f68;
    int b = a + 108;
    *(int *)b = (int)R09592f68 + 48;
    P080753b4(b);
    P085f9bc4(a);
}
}
