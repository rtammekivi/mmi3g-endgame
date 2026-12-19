/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9T0821bdb8C1EPviih=0x0821bd60 _Znwj=0x0807e738 _ZN9T0821e2d8C1EPviih=0x0821e280 _Znwj=0x0807e738 _ZN9T0821f310C1EPviih=0x0821f2b8 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct T0821bdb8 {
    T0821bdb8(void *a, int b, int c, unsigned char d);
    char m[40];
};
void add0821bdb8(char *l, T0821bdb8 *t) __asm__("FUN_08227c94");
extern char ctx0821bdb8[] __asm__("d_09b9e6ec");
extern const char fmt0821bdb8[] __asm__("s_09421110");
void trace0821bdb8(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f0821bdb8(char *p, int b, int c, unsigned char d) __asm__("FUN_0821bdb8");
void f0821bdb8(char *p, int b, int c, unsigned char d)
{
    T0821bdb8 *t = new T0821bdb8(p, b, c, d);
    if (t)
        add0821bdb8(p + 0x0000b8ac, t);
    else
        trace0821bdb8(ctx0821bdb8, fmt0821bdb8);
}

struct T0821e2d8 {
    T0821e2d8(void *a, int b, int c, unsigned char d);
    char m[40];
};
void add0821e2d8(char *l, T0821e2d8 *t) __asm__("FUN_08227c94");
extern char ctx0821e2d8[] __asm__("d_09b9e6ec");
extern const char fmt0821e2d8[] __asm__("s_09421b9c");
void trace0821e2d8(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f0821e2d8(char *p, int b, int c, unsigned char d) __asm__("FUN_0821e2d8");
void f0821e2d8(char *p, int b, int c, unsigned char d)
{
    T0821e2d8 *t = new T0821e2d8(p, b, c, d);
    if (t)
        add0821e2d8(p + 0x00028e9c, t);
    else
        trace0821e2d8(ctx0821e2d8, fmt0821e2d8);
}

struct T0821f310 {
    T0821f310(void *a, int b, int c, unsigned char d);
    char m[40];
};
void add0821f310(char *l, T0821f310 *t) __asm__("FUN_08227c94");
extern char ctx0821f310[] __asm__("d_09b9e6ec");
extern const char fmt0821f310[] __asm__("s_094227a8");
void trace0821f310(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f0821f310(char *p, int b, int c, unsigned char d) __asm__("FUN_0821f310");
void f0821f310(char *p, int b, int c, unsigned char d)
{
    T0821f310 *t = new T0821f310(p, b, c, d);
    if (t)
        add0821f310(p + 0x00018754, t);
    else
        trace0821f310(ctx0821f310, fmt0821f310);
}
