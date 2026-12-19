/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
struct S12 {
    int a, b, c;
};
char *mk081d3074(void *a, int k) __asm__("FUN_081d2f60");
void send081d3074(void *a, char *m) __asm__("FUN_08093164");
void f081d3074(void *a, const S12 *b) __asm__("FUN_081d3074");
void f081d3074(void *a, const S12 *b)
{
    char *m = mk081d3074(a, 3);
    *(S12 *)(m + 56) = *b;
    send081d3074(a, m);
}

char *mk081d334c(void *a, int k) __asm__("FUN_081d2f60");
void send081d334c(void *a, char *m) __asm__("FUN_08093164");
void f081d334c(void *a, const S12 *b) __asm__("FUN_081d334c");
void f081d334c(void *a, const S12 *b)
{
    char *m = mk081d334c(a, 15);
    *(S12 *)(m + 56) = *b;
    send081d334c(a, m);
}

char *mk081d63f0(void *a, int k) __asm__("FUN_081d635c");
void send081d63f0(void *a, char *m) __asm__("FUN_08093164");
void f081d63f0(void *a, const S12 *b) __asm__("FUN_081d63f0");
void f081d63f0(void *a, const S12 *b)
{
    char *m = mk081d63f0(a, 1);
    *(S12 *)(m + 72) = *b;
    send081d63f0(a, m);
}

char *mk081dede8(void *a, int k) __asm__("FUN_081ded28");
void send081dede8(void *a, char *m) __asm__("FUN_08093164");
void f081dede8(void *a, const S12 *b) __asm__("FUN_081dede8");
void f081dede8(void *a, const S12 *b)
{
    char *m = mk081dede8(a, 1);
    *(S12 *)(m + 56) = *b;
    send081dede8(a, m);
}
