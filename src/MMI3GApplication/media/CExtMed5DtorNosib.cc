/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls */
extern "C" {
extern char R0958c15c[] __asm__("d_0958c15c");
extern char R0958c248[] __asm__("d_0958c248");
extern char R0958c25c[] __asm__("d_0958c25c");
void P08c6f068(int, int) __asm__("FUN_08c6f068");
void P08077774(int) __asm__("FUN_08077774");
void P085d70e8(int) __asm__("FUN_085d70e8");
void P085d70b8(int) __asm__("FUN_085d70b8");
void P085d4978(int) __asm__("FUN_085d4978");
void P08391aa4(int) __asm__("FUN_08391aa4");
void P080b43a4(int) __asm__("FUN_080b43a4");
void P08f8e4e4(int) __asm__("FUN_08f8e4e4");
void P0807e414(int) __asm__("FUN_0807e414");
void FUN_085d71e8(int a) {
    int b = a + 12;
    int c = a + 28;
    *(int *)a = (int)R0958c15c;
    *(int *)b = (int)R0958c248;
    *(int *)c = (int)R0958c25c;
    int p = *(int *)(a + 44);
    if (p) {
        P08c6f068(p, b);
        *(int *)(a + 44) = 0;
    }
    P08077774(a + 288);
    P085d70e8(a + 236);
    P085d70b8(a + 156);
    P085d4978(a + 56);
    P08391aa4(c);
    P080b43a4(b);
    P08f8e4e4(a);
}
}
