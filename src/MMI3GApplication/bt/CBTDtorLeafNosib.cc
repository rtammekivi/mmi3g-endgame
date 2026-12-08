/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls */
extern "C" {
extern char R09521c78[] __asm__("d_09521c78");
void P08487834(int) __asm__("FUN_08487834");
void P0848db1c(int) __asm__("FUN_0848db1c");
void P080753b4(int) __asm__("FUN_080753b4");
extern char R09523fa8[] __asm__("d_09523fa8");
extern char R09524184[] __asm__("d_09524184");
void P08493f58(int) __asm__("FUN_08493f58");
void P084c54b8(int) __asm__("FUN_084c54b8");
void P0849fd58(int) __asm__("FUN_0849fd58");
void P084cc244(int) __asm__("FUN_084cc244");
extern char R0952c8e8[] __asm__("d_0952c8e8");
extern char R0952c988[] __asm__("d_0952c988");
void P084a1978(int) __asm__("FUN_084a1978");
void P084d0d34(int) __asm__("FUN_084d0d34");
extern char R09537bf4[] __asm__("d_09537bf4");
void P084bdc00(int) __asm__("FUN_084bdc00");
void P084cd2fc(int) __asm__("FUN_084cd2fc");
void P08077774(int) __asm__("FUN_08077774");
void P0849ebdc(int) __asm__("FUN_0849ebdc");
void P084cad18(int) __asm__("FUN_084cad18");
void P08fb971c(int) __asm__("FUN_08fb971c");
void P084a6a7c(int) __asm__("FUN_084a6a7c");
void P084bc34c(int) __asm__("FUN_084bc34c");
void P084db054(int) __asm__("FUN_084db054");
void FUN_084866fc(int a) {
    int b = a + 20;
    *(int *)a = 156375964;
    *(int *)(a + 20) = 156376064;
    int c = a + 144;
    *(int *)c = (int)R09521c78;
    P08487834(c);
    P0848db1c(b);
    P080753b4(a);
}
void FUN_0848f3b4(int a) {
    int b = a + 20;
    *(int *)a = 156384596;
    *(int *)(a + 20) = (int)R09523fa8;
    int c = a + 136;
    *(int *)c = (int)R09524184;
    P08493f58(c);
    P084c54b8(b);
    P080753b4(a);
}
void FUN_0849f864(int a) {
    int b = a + 20;
    *(int *)a = 156418004;
    *(int *)(a + 20) = 156418060;
    int c = a + 128;
    *(int *)c = 156418128;
    P0849fd58(c);
    P084cc244(b);
    P080753b4(a);
}
void FUN_084a0b88(int a) {
    int b = a + 20;
    *(int *)a = 156420192;
    *(int *)(a + 20) = (int)R0952c8e8;
    int c = a + 168;
    *(int *)c = (int)R0952c988;
    P084a1978(c);
    P084d0d34(b);
    P080753b4(a);
}
void FUN_084bcdd4(int a) {
    int b = a + 20;
    *(int *)a = 156465908;
    *(int *)(a + 20) = 156466024;
    int c = a + 152;
    *(int *)c = (int)R09537bf4;
    P084bdc00(c);
    P084cd2fc(b);
    P080753b4(a);
}
void FUN_0849e3dc(int a) {
    int b = a + 20;
    *(int *)a = 156416208;
    *(int *)(a + 20) = 156416256;
    int c = a + 140;
    *(int *)c = 156416328;
    P08077774(a + 296);
    P0849ebdc(c);
    P084cad18(b);
    P080753b4(a);
}
void FUN_084a6448(int a) {
    int b = a + 20;
    *(int *)a = 156426320;
    *(int *)(a + 20) = 156426344;
    int c = a + 176;
    *(int *)c = 156426380;
    P08077774(a + 284);
    P08fb971c(c);
    P084a6a7c(b);
    P080753b4(a);
}
void FUN_084bbb68(int a) {
    int b = a + 20;
    *(int *)a = 156464208;
    *(int *)(a + 20) = 156464264;
    int c = a + 136;
    *(int *)c = 156464332;
    P08077774(a + 300);
    P084bc34c(c);
    P084db054(b);
    P080753b4(a);
}
}
