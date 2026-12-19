/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S083e649c {
    int a;
    int b;
};
void rd083e649c(void *a, void *b, int *v) __asm__("FUN_0807c07c");
void *op083e649c(char *p) __asm__("FUN_08465ab4");
void put083e649c(void *p, S083e649c *s) __asm__("FUN_08465bd4");
void cl083e649c(void *p) __asm__("FUN_08465af8");
extern char k0083e649c[] __asm__("d_09cdaa44");
extern char k1083e649c[] __asm__("d_09cdaa34");
extern char *G083e649c __asm__("d_09cda7b0");
int f083e649c() __asm__("FUN_083e649c");
int f083e649c()
{
    int v = 0;
    rd083e649c(k0083e649c, k1083e649c, &v);
    void *p = op083e649c(G083e649c + 17);
    if (p) {
        S083e649c s = { v, 0 };
        put083e649c(p, &s);
        cl083e649c(p);
    }
    return 0;
}

struct S083e65a4 {
    int a;
    int b;
};
void rd083e65a4(void *a, void *b, int *v) __asm__("FUN_0807c07c");
void *op083e65a4(char *p) __asm__("FUN_08465ab4");
void put083e65a4(void *p, S083e65a4 *s) __asm__("FUN_08465c0c");
void cl083e65a4(void *p) __asm__("FUN_08465af8");
extern char k0083e65a4[] __asm__("d_09cda9cc");
extern char k1083e65a4[] __asm__("d_09cda9bc");
extern char *G083e65a4 __asm__("d_09cda7b0");
int f083e65a4() __asm__("FUN_083e65a4");
int f083e65a4()
{
    int v = 0;
    rd083e65a4(k0083e65a4, k1083e65a4, &v);
    void *p = op083e65a4(G083e65a4 + 17);
    if (p) {
        S083e65a4 s = { v, 0 };
        put083e65a4(p, &s);
        cl083e65a4(p);
    }
    return 0;
}
