/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
struct S12 {
    int a, b, c;
};
inline void put(char *d, const char &s)
{
    *d = s;
}
char *mk081cc2e4(void *a, int k) __asm__("FUN_081cc294");
void send081cc2e4(void *a, char *m) __asm__("FUN_08093164");
void f081cc2e4(void *a, const S12 *b, char c) __asm__("FUN_081cc2e4");
void f081cc2e4(void *a, const S12 *b, char c)
{
    char *m = mk081cc2e4(a, 0);
    *(S12 *)(m + 56) = *b;
    put((char *)(m + 68), c);
    send081cc2e4(a, m);
}

char *mk081cc42c(void *a, int k) __asm__("FUN_081cc294");
void send081cc42c(void *a, char *m) __asm__("FUN_08093164");
void f081cc42c(void *a, const S12 *b, char c) __asm__("FUN_081cc42c");
void f081cc42c(void *a, const S12 *b, char c)
{
    char *m = mk081cc42c(a, 5);
    *(S12 *)(m + 56) = *b;
    put((char *)(m + 82), c);
    send081cc42c(a, m);
}

char *mk081ce6bc(void *a, int k) __asm__("FUN_081ce594");
void send081ce6bc(void *a, char *m) __asm__("FUN_08093164");
void f081ce6bc(void *a, const S12 *b, char c) __asm__("FUN_081ce6bc");
void f081ce6bc(void *a, const S12 *b, char c)
{
    char *m = mk081ce6bc(a, 3);
    *(S12 *)(m + 64) = *b;
    put((char *)(m + 77), c);
    send081ce6bc(a, m);
}
