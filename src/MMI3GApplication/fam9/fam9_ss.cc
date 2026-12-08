/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char xa[] __asm__("d_09cdb490");
extern char xb[] __asm__("s_095078c0");
extern char xc[] __asm__("d_09cdb48c");
extern char xd[] __asm__("s_09507910");
extern char *xe __asm__("d_09cdb488");
void cb080795a8(const void *, const void *) __asm__("FUN_080795a8");
void cb08078040(const void *, const void *) __asm__("FUN_08078040");
void cb08077774(const void *) __asm__("FUN_08077774");
void cb08079644(const void *) __asm__("FUN_08079644");
void staticInit0840a438(int initialize, int priority) __asm__("FUN_0840a438");

void staticInit0840a438(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        cb080795a8(xa, xb);
    if (int c = g) {
        cb08078040(xc, xd);
        xe = xc;
    }
    g = priority == k && initialize == 0;
    if (int c = g)
        cb08077774(xc);
    if (int c = g)
        cb08079644(xa);
}
extern char ya[] __asm__("d_09cdb69c");
extern char yb[] __asm__("s_0950f2b0");
extern char yc[] __asm__("d_09cdb698");
extern char yd[] __asm__("s_0950f304");
extern char *ye __asm__("d_09cdb694");
void staticInit08424a00(int initialize, int priority) __asm__("FUN_08424a00");

void staticInit08424a00(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        cb080795a8(ya, yb);
    if (int c = g) {
        cb08078040(yc, yd);
        ye = yc;
    }
    g = priority == k && initialize == 0;
    if (int c = g)
        cb08077774(yc);
    if (int c = g)
        cb08079644(ya);
}
