/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:         _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int *g0806f750(int *, int *) __asm__("FUN_080613b4");
int *f0806f750(int *a, int *b) __asm__("FUN_0806f750");
int *f0806f750(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g0806f750(a + 1, b);
    }
    return a;
}

int *g0810fa80(int *, int *) __asm__("FUN_080641d0");
int *f0810fa80(int *a, int *b) __asm__("FUN_0810fa80");
int *f0810fa80(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g0810fa80(a + 1, b);
    }
    return a;
}

int *g08132f40(int *, int *) __asm__("FUN_08344ee0");
int *f08132f40(int *a, int *b) __asm__("FUN_08132f40");
int *f08132f40(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g08132f40(a + 1, b);
    }
    return a;
}

int *g08133520(int *, int *) __asm__("FUN_0833f170");
int *f08133520(int *a, int *b) __asm__("FUN_08133520");
int *f08133520(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g08133520(a + 1, b);
    }
    return a;
}

int *g081574b0(int *, int *) __asm__("FUN_0807d6b4");
int *f081574b0(int *a, int *b) __asm__("FUN_081574b0");
int *f081574b0(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g081574b0(a + 1, b);
    }
    return a;
}

int *g0830e6c4(int *, int *) __asm__("FUN_080b1208");
int *f0830e6c4(int *a, int *b) __asm__("FUN_0830e6c4");
int *f0830e6c4(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g0830e6c4(a + 1, b);
    }
    return a;
}

int *g08311cc0(int *, int *) __asm__("FUN_08330018");
int *f08311cc0(int *a, int *b) __asm__("FUN_08311cc0");
int *f08311cc0(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g08311cc0(a + 1, b);
    }
    return a;
}

int *g083d1a3c(int *, int *) __asm__("FUN_0846791c");
int *f083d1a3c(int *a, int *b) __asm__("FUN_083d1a3c");
int *f083d1a3c(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g083d1a3c(a + 1, b);
    }
    return a;
}
