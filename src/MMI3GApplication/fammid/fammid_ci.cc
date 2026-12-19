/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct P0845c1ac {
    int x;
    int y;
};
char *mk0845c1ac(void *a, int n) __asm__("FUN_0845be3c");
int set0845c1ac(char *p, int v) __asm__("FUN_080641d0");
void add0845c1ac(void *a, char *n) __asm__("FUN_08093164");
void f0845c1ac(void *a, const P0845c1ac *b, int c) __asm__("FUN_0845c1ac");
void f0845c1ac(void *a, const P0845c1ac *b, int c)
{
    char *n = mk0845c1ac(a, 12);
    char *m = n + 56;
    *(P0845c1ac *)(m + 36) = *b;
    set0845c1ac(m + 72, c);
    add0845c1ac(a, n);
}

struct P0845ca3c {
    int x;
    int y;
};
char *mk0845ca3c(void *a, int n) __asm__("FUN_0845be3c");
int set0845ca3c(char *p, int v) __asm__("FUN_0845c9fc");
void add0845ca3c(void *a, char *n) __asm__("FUN_08093164");
void f0845ca3c(void *a, const P0845ca3c *b, int c) __asm__("FUN_0845ca3c");
void f0845ca3c(void *a, const P0845ca3c *b, int c)
{
    char *n = mk0845ca3c(a, 17);
    char *m = n + 56;
    *(P0845ca3c *)(m + 36) = *b;
    set0845ca3c(m + 104, c);
    add0845ca3c(a, n);
}
