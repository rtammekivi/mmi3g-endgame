/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9T0820df6cC1EPviih=0x0820df14 _Znwj=0x0807e738 _ZN9T0821a49cC1EPviih=0x0821a444 _Znwj=0x0807e738 _ZN9T0821cf04C1EPviih=0x0821ceac _Znwj=0x0807e738 _ZN9T08223420C1EPviih=0x082233c8 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct T0820df6c {
    T0820df6c(void *a, int b, int c, unsigned char d);
    char m[40];
};
void add0820df6c(char *l, T0820df6c *t) __asm__("FUN_08227c94");
extern char ctx0820df6c[] __asm__("d_09b9e6ec");
extern const char fmt0820df6c[] __asm__("s_0941e040");
void trace0820df6c(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f0820df6c(char *p, int b, int c, unsigned char d) __asm__("FUN_0820df6c");
void f0820df6c(char *p, int b, int c, unsigned char d)
{
    T0820df6c *t = new T0820df6c(p, b, c, d);
    if (t)
        add0820df6c(p + 6620, t);
    else
        trace0820df6c(ctx0820df6c, fmt0820df6c);
}

struct T0821a49c {
    T0821a49c(void *a, int b, int c, unsigned char d);
    char m[40];
};
void add0821a49c(char *l, T0821a49c *t) __asm__("FUN_08227c94");
extern char ctx0821a49c[] __asm__("d_09b9e6ec");
extern const char fmt0821a49c[] __asm__("s_094206b4");
void trace0821a49c(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f0821a49c(char *p, int b, int c, unsigned char d) __asm__("FUN_0821a49c");
void f0821a49c(char *p, int b, int c, unsigned char d)
{
    T0821a49c *t = new T0821a49c(p, b, c, d);
    if (t)
        add0821a49c(p + 3116, t);
    else
        trace0821a49c(ctx0821a49c, fmt0821a49c);
}

struct T0821cf04 {
    T0821cf04(void *a, int b, int c, unsigned char d);
    char m[40];
};
void add0821cf04(char *l, T0821cf04 *t) __asm__("FUN_08227c94");
extern char ctx0821cf04[] __asm__("d_09b9e6ec");
extern const char fmt0821cf04[] __asm__("s_0942144c");
void trace0821cf04(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f0821cf04(char *p, int b, int c, unsigned char d) __asm__("FUN_0821cf04");
void f0821cf04(char *p, int b, int c, unsigned char d)
{
    T0821cf04 *t = new T0821cf04(p, b, c, d);
    if (t)
        add0821cf04(p + 9988, t);
    else
        trace0821cf04(ctx0821cf04, fmt0821cf04);
}

struct T08223420 {
    T08223420(void *a, int b, int c, unsigned char d);
    char m[40];
};
void add08223420(char *l, T08223420 *t) __asm__("FUN_08227c94");
extern char ctx08223420[] __asm__("d_09b9e6ec");
extern const char fmt08223420[] __asm__("s_09422d44");
void trace08223420(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f08223420(char *p, int b, int c, unsigned char d) __asm__("FUN_08223420");
void f08223420(char *p, int b, int c, unsigned char d)
{
    T08223420 *t = new T08223420(p, b, c, d);
    if (t)
        add08223420(p + 14088, t);
    else
        trace08223420(ctx08223420, fmt08223420);
}
