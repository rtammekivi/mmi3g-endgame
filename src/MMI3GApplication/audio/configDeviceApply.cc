/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c */

extern char d_09cdbeb4[] __asm__("d_09cdbeb4");
extern const char d_09cdbe5c[] __asm__("d_09cdbe5c");
extern const char d_09cdbe4c[] __asm__("d_09cdbe4c");
extern const char d_09cdbe3c[] __asm__("d_09cdbe3c");
extern const char d_09cdbe2c[] __asm__("d_09cdbe2c");
extern const char d_09510970[] __asm__("d_09510970");
extern const char d_09510988[] __asm__("d_09510988");
struct Log {
    void *l;
    Log(void *ctx);
    ~Log();
    void printf(const char *fmt, ...) __asm__("FUN_08079ddc");
};
void getv084277a0(const char *a, const char *b, int *out) __asm__("FUN_0807c07c");
char *open084277a0(const char *) __asm__("FUN_0847dc20");
void set084277a0(char *, const char &, const char &, bool) __asm__("FUN_0847ddfc");
void close084277a0(char *) __asm__("FUN_0847dc64");
void *f084277a0(void *ret) __asm__("FUN_084277a0");
void *f084277a0(void *ret)
{
    Log log(d_09cdbeb4);
    int a = -1;
    int b = -1;
    int c = -1;
    getv084277a0(d_09cdbe5c, d_09cdbe4c, &a);
    getv084277a0(d_09cdbe5c, d_09cdbe3c, &b);
    getv084277a0(d_09cdbe5c, d_09cdbe2c, &c);
    char *h = open084277a0(d_09510970);
    if (h) {
        log.printf(d_09510988, a, b, c);
        set084277a0(h, (char)a, (char)b, c > 0);
        close084277a0(h);
    }
    return ret;
}
