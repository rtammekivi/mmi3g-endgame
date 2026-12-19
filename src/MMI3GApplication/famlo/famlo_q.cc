/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
struct S12 {
    int a, b, c;
};
char *mk081cc47c(void *a, int k) __asm__("FUN_081cc294");
int asg081cc47c(void *d, const void *s) __asm__("FUN_080641d0");
void send081cc47c(void *a, char *m) __asm__("FUN_08093164");
void f081cc47c(void *a, const S12 *b, const void *c) __asm__("FUN_081cc47c");
void f081cc47c(void *a, const S12 *b, const void *c)
{
    char *m = mk081cc47c(a, 6);
    *(S12 *)(m + 56) = *b;
    asg081cc47c(m + 84, c);
    send081cc47c(a, m);
}

char *mk081cc514(void *a, int k) __asm__("FUN_081cc294");
int asg081cc514(void *d, const void *s) __asm__("FUN_080641d0");
void send081cc514(void *a, char *m) __asm__("FUN_08093164");
void f081cc514(void *a, const S12 *b, const void *c) __asm__("FUN_081cc514");
void f081cc514(void *a, const S12 *b, const void *c)
{
    char *m = mk081cc514(a, 8);
    *(S12 *)(m + 56) = *b;
    asg081cc514(m + 108, c);
    send081cc514(a, m);
}

char *mk081d6430(void *a, int k) __asm__("FUN_081d635c");
int asg081d6430(void *d, const void *s) __asm__("FUN_0807d6b4");
void send081d6430(void *a, char *m) __asm__("FUN_08093164");
void f081d6430(void *a, const S12 *b, const void *c) __asm__("FUN_081d6430");
void f081d6430(void *a, const S12 *b, const void *c)
{
    char *m = mk081d6430(a, 2);
    *(S12 *)(m + 72) = *b;
    asg081d6430(m + 84, c);
    send081d6430(a, m);
}

char *mk081d7f4c(void *a, int k) __asm__("FUN_081d7ea8");
int asg081d7f4c(void *d, const void *s) __asm__("FUN_08e3abb0");
void send081d7f4c(void *a, char *m) __asm__("FUN_08093164");
void f081d7f4c(void *a, const S12 *b, const void *c) __asm__("FUN_081d7f4c");
void f081d7f4c(void *a, const S12 *b, const void *c)
{
    char *m = mk081d7f4c(a, 1);
    *(S12 *)(m + 56) = *b;
    asg081d7f4c(m + 72, c);
    send081d7f4c(a, m);
}

char *mk081d80e4(void *a, int k) __asm__("FUN_081d7ea8");
int asg081d80e4(void *d, const void *s) __asm__("FUN_08e3abb0");
void send081d80e4(void *a, char *m) __asm__("FUN_08093164");
void f081d80e4(void *a, const S12 *b, const void *c) __asm__("FUN_081d80e4");
void f081d80e4(void *a, const S12 *b, const void *c)
{
    char *m = mk081d80e4(a, 5);
    *(S12 *)(m + 56) = *b;
    asg081d80e4(m + 72, c);
    send081d80e4(a, m);
}

char *mk081d8138(void *a, int k) __asm__("FUN_081d7ea8");
int asg081d8138(void *d, const void *s) __asm__("FUN_08e3abb0");
void send081d8138(void *a, char *m) __asm__("FUN_08093164");
void f081d8138(void *a, const S12 *b, const void *c) __asm__("FUN_081d8138");
void f081d8138(void *a, const S12 *b, const void *c)
{
    char *m = mk081d8138(a, 6);
    *(S12 *)(m + 56) = *b;
    asg081d8138(m + 72, c);
    send081d8138(a, m);
}
