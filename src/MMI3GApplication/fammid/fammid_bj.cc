/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char c10826a730[] __asm__("d_09c90980");
extern const char s10826a730[] __asm__("s_09430dc0");
extern char c20826a730[] __asm__("d_09c90930");
extern const char s20826a730[] __asm__("s_09430de4");
void tr0826a730(void *c, const char *f, ...) __asm__("FUN_08e832b0");
void g0826a730(void *self, int a, int b) __asm__("FUN_0826a05c");
void f0826a730(void *self, const int *x) __asm__("FUN_0826a730");
void f0826a730(void *self, const int *x)
{
    int v = x[2];
    if (v)
        tr0826a730(c10826a730, s10826a730, v);
    else
        tr0826a730(c20826a730, s20826a730);
    g0826a730(self, 6, 0);
}

extern char c10826a780[] __asm__("d_09c90980");
extern const char s10826a780[] __asm__("s_09430e08");
extern char c20826a780[] __asm__("d_09c90930");
extern const char s20826a780[] __asm__("s_09430e2c");
void tr0826a780(void *c, const char *f, ...) __asm__("FUN_08e832b0");
void g0826a780(void *self, int a, int b) __asm__("FUN_0826a05c");
void f0826a780(void *self, const int *x) __asm__("FUN_0826a780");
void f0826a780(void *self, const int *x)
{
    int v = x[2];
    if (v)
        tr0826a780(c10826a780, s10826a780, v);
    else
        tr0826a780(c20826a780, s20826a780);
    g0826a780(self, 4, 0);
}
