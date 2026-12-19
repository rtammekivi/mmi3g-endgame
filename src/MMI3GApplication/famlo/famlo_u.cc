/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int get082b5f20(int k) __asm__("FUN_082b5e74");
extern const char dflt082b5f20[] __asm__("d_09464748");
extern char ctx082b5f20[] __asm__("d_09cb7b34");
extern const char fmt082b5f20[] __asm__("s_0946474c");
void trace082b5f20(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f082b5f20(const char *x) __asm__("FUN_082b5f20");
void f082b5f20(const char *x)
{
    int r = get082b5f20(1);
    if (r)
        trace082b5f20(ctx082b5f20, fmt082b5f20, x ? x : dflt082b5f20, r);
}

int get082b5f6c(int k) __asm__("FUN_082b5e74");
extern const char dflt082b5f6c[] __asm__("d_09464748");
extern char ctx082b5f6c[] __asm__("d_09cb7b34");
extern const char fmt082b5f6c[] __asm__("s_09464778");
void trace082b5f6c(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f082b5f6c(const char *x) __asm__("FUN_082b5f6c");
void f082b5f6c(const char *x)
{
    int r = get082b5f6c(0);
    if (r)
        trace082b5f6c(ctx082b5f6c, fmt082b5f6c, x ? x : dflt082b5f6c, r);
}

int get082b60f8(int k) __asm__("FUN_082b5de4");
extern const char dflt082b60f8[] __asm__("d_09464748");
extern char ctx082b60f8[] __asm__("d_09cb7b34");
extern const char fmt082b60f8[] __asm__("s_09464870");
void trace082b60f8(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f082b60f8(const char *x) __asm__("FUN_082b60f8");
void f082b60f8(const char *x)
{
    int r = get082b60f8(1);
    if (r)
        trace082b60f8(ctx082b60f8, fmt082b60f8, x ? x : dflt082b60f8, r);
}

int get082b6144(int k) __asm__("FUN_082b5de4");
extern const char dflt082b6144[] __asm__("d_09464748");
extern char ctx082b6144[] __asm__("d_09cb7b34");
extern const char fmt082b6144[] __asm__("s_09464890");
void trace082b6144(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f082b6144(const char *x) __asm__("FUN_082b6144");
void f082b6144(const char *x)
{
    int r = get082b6144(0);
    if (r)
        trace082b6144(ctx082b6144, fmt082b6144, x ? x : dflt082b6144, r);
}
