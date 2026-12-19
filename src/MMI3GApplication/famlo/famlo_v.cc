/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int get082b5fb8(int k, int l) __asm__("FUN_082b5d20");
extern const char dflt082b5fb8[] __asm__("d_09464748");
extern char ctx082b5fb8[] __asm__("d_09cb7b34");
extern const char fmt082b5fb8[] __asm__("s_094647a4");
void trace082b5fb8(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f082b5fb8(const char *x) __asm__("FUN_082b5fb8");
void f082b5fb8(const char *x)
{
    int r = get082b5fb8(1, -1);
    if (r)
        trace082b5fb8(ctx082b5fb8, fmt082b5fb8, x ? x : dflt082b5fb8, r);
}

int get082b6008(int k, int l) __asm__("FUN_082b5d20");
extern const char dflt082b6008[] __asm__("d_09464748");
extern char ctx082b6008[] __asm__("d_09cb7b34");
extern const char fmt082b6008[] __asm__("s_094647c8");
void trace082b6008(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f082b6008(const char *x) __asm__("FUN_082b6008");
void f082b6008(const char *x)
{
    int r = get082b6008(0, -1);
    if (r)
        trace082b6008(ctx082b6008, fmt082b6008, x ? x : dflt082b6008, r);
}

int get082b6058(int k, int l) __asm__("FUN_082b5d20");
extern const char dflt082b6058[] __asm__("d_09464748");
extern char ctx082b6058[] __asm__("d_09cb7b34");
extern const char fmt082b6058[] __asm__("s_094647f0");
void trace082b6058(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f082b6058(const char *x) __asm__("FUN_082b6058");
void f082b6058(const char *x)
{
    int r = get082b6058(-1, 1);
    if (r)
        trace082b6058(ctx082b6058, fmt082b6058, x ? x : dflt082b6058, r);
}

int get082b60a8(int k, int l) __asm__("FUN_082b5d20");
extern const char dflt082b60a8[] __asm__("d_09464748");
extern char ctx082b60a8[] __asm__("d_09cb7b34");
extern const char fmt082b60a8[] __asm__("s_09464840");
void trace082b60a8(void *ctx, const char *fmt, ...) __asm__("FUN_08e832b0");
void f082b60a8(const char *x) __asm__("FUN_082b60a8");
void f082b60a8(const char *x)
{
    int r = get082b60a8(0, 0);
    if (r)
        trace082b60a8(ctx082b60a8, fmt082b60a8, x ? x : dflt082b60a8, r);
}
