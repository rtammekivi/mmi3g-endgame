/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char v086a3f04[] __asm__("d_095c0fe8");
void g1086a3f04(char *) __asm__("FUN_086c76ac");
void g2086a3f04(char *) __asm__("FUN_0860cbe4");
void g3086a3f04(char *) __asm__("FUN_0860a234");
void f086a3f04(char *p, int a) __asm__("FUN_086a3f04");
void f086a3f04(char *p, int a)
{
    g1086a3f04(p);
    g2086a3f04(p + 4);
    *(int *)(p + 20) = a;
    *(char **)p = v086a3f04;
    *(char **)(p + 4) = v086a3f04 + 20;
    g3086a3f04(p + 4);
}

extern char v086a4284[] __asm__("d_095c1034");
void g1086a4284(char *) __asm__("FUN_086c76ac");
void g2086a4284(char *) __asm__("FUN_086a4260");
void g3086a4284(char *) __asm__("FUN_086a3f50");
void f086a4284(char *p, int a) __asm__("FUN_086a4284");
void f086a4284(char *p, int a)
{
    g1086a4284(p);
    g2086a4284(p + 4);
    *(int *)(p + 20) = a;
    *(char **)p = v086a4284;
    *(char **)(p + 4) = v086a4284 + 20;
    g3086a4284(p + 4);
}

extern char v086a4454[] __asm__("d_095c1070");
void g1086a4454(char *) __asm__("FUN_086c76ac");
void g2086a4454(char *) __asm__("FUN_08626ea4");
void g3086a4454(char *) __asm__("FUN_08623880");
void f086a4454(char *p, int a) __asm__("FUN_086a4454");
void f086a4454(char *p, int a)
{
    g1086a4454(p);
    g2086a4454(p + 4);
    *(int *)(p + 20) = a;
    *(char **)p = v086a4454;
    *(char **)(p + 4) = v086a4454 + 20;
    g3086a4454(p + 4);
}
