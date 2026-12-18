/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char R_d_0985e454[] __asm__("d_0985e454");
extern char G_d_09a6ba18[] __asm__("d_09a6ba18");
void V0_08e04cfc(int) __asm__("FUN_08098884");
void V1_08e04cfc(int, int, char *) __asm__("FUN_0809ca50");
void V2e_08e04cfc(int, int) __asm__("FUN_0809e120");
void V2f_08e04cfc(int, int) __asm__("FUN_0809e178");
void V3_08e04cfc(int, int, int) __asm__("FUN_0809b69c");
void F_08e04cfc(int a) __asm__("FUN_08e04cfc");
void F_08e04cfc(int a)
{
    V0_08e04cfc(a);
    *(int *)a = (int)R_d_0985e454;
    V1_08e04cfc((332 + a), 0, G_d_09a6ba18);
    *(int *)(a + 4) = 1;
    *(int *)((188 + a) + 4) = 1;
    *(int *)(a + 8) = 0;
    *(int *)((188 + a) + 12) = 1;
    *(int *)(a + 12) = 1;
    *(short *)(a + 16) = 1143;
    *(int *)((188 + a) + 8) = 0;
    *(int *)((188 + a) + 16) = 0;
    *(int *)(a + 20) = 36867;
    V2e_08e04cfc((140 + a), 1);
    V2f_08e04cfc((140 + a), (332 + a));
    V2e_08e04cfc((a + 272), 1);
    V2f_08e04cfc((a + 272), (332 + a));
    V2e_08e04cfc((a + 252), 0);
    V2e_08e04cfc((a + 232), 1);
    V3_08e04cfc((a + 180), 1, 0);
}
