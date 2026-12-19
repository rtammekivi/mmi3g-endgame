/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct P0845bec4 {
    int x;
    int y;
};
char *mk0845bec4(void *a, int n) __asm__("FUN_0845be3c");
int set0845bec4(char *p, int v) __asm__("FUN_080641d0");
void add0845bec4(void *a, char *n) __asm__("FUN_08093164");
void f0845bec4(void *a, const P0845bec4 *b, int c, const int *d) __asm__("FUN_0845bec4");
void f0845bec4(void *a, const P0845bec4 *b, int c, const int *d)
{
    char *n = mk0845bec4(a, 11);
    char *m = n + 56;
    *(P0845bec4 *)(m + 4) = *b;
    set0845bec4(n + 68, c);
    *(int *)(m + 16) = *d;
    add0845bec4(a, n);
}

struct P0845bfa8 {
    int x;
    int y;
};
char *mk0845bfa8(void *a, int n) __asm__("FUN_0845be3c");
int set0845bfa8(char *p, int v) __asm__("FUN_080641d0");
void add0845bfa8(void *a, char *n) __asm__("FUN_08093164");
void f0845bfa8(void *a, const P0845bfa8 *b, int c, const int *d) __asm__("FUN_0845bfa8");
void f0845bfa8(void *a, const P0845bfa8 *b, int c, const int *d)
{
    char *n = mk0845bfa8(a, 1);
    char *m = n + 56;
    *(P0845bfa8 *)(m + 36) = *b;
    set0845bfa8(n + 100, c);
    *(int *)(m + 48) = *d;
    add0845bfa8(a, n);
}
