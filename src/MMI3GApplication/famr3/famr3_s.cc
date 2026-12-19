/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Pin {
    char pad[28];
    char *m28;
};
void pset1(void *p, int a) __asm__("FUN_08099c64");
int pcommit(void *p) __asm__("FUN_08099b1a");
int chk308699d28(void *p, bool b) __asm__("FUN_0875da1c");
struct P08699d28 {
    char pad[64];
    Pin in;
    int c(int a, int b) __asm__("FUN_08699d28");
};
int P08699d28::c(int a, int b)
{
    if (!chk308699d28(in.m28 + 632, b == 1))
        return 0;
    pset1(in.m28 + 632, a);
    pcommit(in.m28 + 632);
    return 1;
}
