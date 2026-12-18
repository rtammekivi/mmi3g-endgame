/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void c1_0808290c(int *) __asm__("FUN_080825f0");
void c2_0808290c(int *, void *, int *) __asm__("FUN_0808264c");
int g_0808290c(void *, int *) __asm__("FUN_080828b4");
void d1_0808290c(int *) __asm__("FUN_0808260c");
void d2_0808290c(int *) __asm__("FUN_080825d8");
int f0808290c(void *a, void *b) __asm__("FUN_0808290c");
int f0808290c(void *a, void *b)
{
    int t2[2];
    int *p2 = t2;
    int t1[3];
    c1_0808290c(p2);
    c2_0808290c(t1, b, p2);
    int r = g_0808290c(a, t1);
    d1_0808290c(t1);
    d2_0808290c(p2);
    return r;
}

void c1_0830e660(int *) __asm__("FUN_0832fff8");
void c2_0830e660(int *, void *, int *) __asm__("FUN_08309b30");
int g_0830e660(void *, int *) __asm__("FUN_0830e608");
void d1_0830e660(int *) __asm__("FUN_08309b4c");
void d2_0830e660(int *) __asm__("FUN_08330060");
int f0830e660(void *a, void *b) __asm__("FUN_0830e660");
int f0830e660(void *a, void *b)
{
    int t2[2];
    int *p2 = t2;
    int t1[3];
    c1_0830e660(p2);
    c2_0830e660(t1, b, p2);
    int r = g_0830e660(a, t1);
    d1_0830e660(t1);
    d2_0830e660(p2);
    return r;
}
