/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
struct S12 {
    int a, b, c;
};
char *mk081d338c(void *a, int k) __asm__("FUN_081d2f60");
int asg081d338c(void *d, const void *s) __asm__("FUN_0807d6b4");
void send081d338c(void *a, char *m) __asm__("FUN_08093164");
void f081d338c(void *a, const S12 *b, const void *c) __asm__("FUN_081d338c");
void f081d338c(void *a, const S12 *b, const void *c)
{
    char *m = mk081d338c(a, 16);
    char *d = m + 56;
    *(S12 *)d = *b;
    asg081d338c(d + 2616, c);
    send081d338c(a, m);
}

char *mk081d830c(void *a, int k) __asm__("FUN_081d7ea8");
int asg081d830c(void *d, const void *s) __asm__("FUN_080641d0");
void send081d830c(void *a, char *m) __asm__("FUN_08093164");
void f081d830c(void *a, const S12 *b, const void *c) __asm__("FUN_081d830c");
void f081d830c(void *a, const S12 *b, const void *c)
{
    char *m = mk081d830c(a, 9);
    char *d = m + 56;
    *(S12 *)d = *b;
    asg081d830c(d + 272, c);
    send081d830c(a, m);
}

char *mk081dd2f0(void *a, int k) __asm__("FUN_081dd0d8");
int asg081dd2f0(void *d, const void *s) __asm__("FUN_081b03bc");
void send081dd2f0(void *a, char *m) __asm__("FUN_08093164");
void f081dd2f0(void *a, const S12 *b, const void *c) __asm__("FUN_081dd2f0");
void f081dd2f0(void *a, const S12 *b, const void *c)
{
    char *m = mk081dd2f0(a, 4);
    char *d = m + 56;
    *(S12 *)d = *b;
    asg081dd2f0(d + 204, c);
    send081dd2f0(a, m);
}
