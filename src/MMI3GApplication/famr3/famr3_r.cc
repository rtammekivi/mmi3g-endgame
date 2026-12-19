/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Pin {
    char pad[28];
    char *m28;
};
void pset1(void *p, int a) __asm__("FUN_08099c64");
int pcommit(void *p) __asm__("FUN_08099b1a");
int chk1086999d0(void *p, unsigned char b) __asm__("FUN_08760548");
int chk2086999d0(void *p, int c) __asm__("FUN_087605a0");
struct P086999d0 {
    char pad[64];
    Pin in;
    int b(int a, int b, int c) __asm__("FUN_086999d0");
};
int P086999d0::b(int a, int b, int c)
{
    if (!chk1086999d0(in.m28 + 6916, b))
        return 0;
    if (!chk2086999d0(in.m28 + 6916, c))
        return 0;
    pset1(in.m28 + 6916, a);
    pcommit(in.m28 + 6916);
    return 1;
}

int chk108699bc8(void *p, unsigned char b) __asm__("FUN_08760a54");
int chk208699bc8(void *p, int c) __asm__("FUN_08760aac");
struct P08699bc8 {
    char pad[64];
    Pin in;
    int b(int a, int b, int c) __asm__("FUN_08699bc8");
};
int P08699bc8::b(int a, int b, int c)
{
    if (!chk108699bc8(in.m28 + 7536, b))
        return 0;
    if (!chk208699bc8(in.m28 + 7536, c))
        return 0;
    pset1(in.m28 + 7536, a);
    pcommit(in.m28 + 7536);
    return 1;
}
