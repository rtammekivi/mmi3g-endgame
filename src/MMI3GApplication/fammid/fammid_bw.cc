/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int a082dc06c(char *self, int k, int b) __asm__("FUN_082dbdc8");
int sep082dc06c(char *self, const char *s) __asm__("FUN_082ac340");
int c082dc06c(char *self, int b) __asm__("FUN_082dc020");
int d082dc06c(char *self, int b, void *x, void *y) __asm__("FUN_082ac384");
extern const char s082dc06c[] __asm__("s_094728cc");
extern char x082dc06c[] __asm__("d_09472c34");
extern char y082dc06c[] __asm__("d_09472c0c");
int f082dc06c(char *self, int b, unsigned fl) __asm__("FUN_082dc06c");
int f082dc06c(char *self, int b, unsigned fl)
{
    int r = 0;
    if (fl & 1)
        r = a082dc06c(self, *(short *)(self + 4), b) > 0;
    if (fl & 2) {
        if (r)
            sep082dc06c(self, s082dc06c);
        r = c082dc06c(self, b) > 0;
    }
    if (fl & 4) {
        if (r)
            sep082dc06c(self, s082dc06c);
        d082dc06c(self, b, x082dc06c, y082dc06c);
    }
    return 1;
}

int a082dd790(char *self, int k, int b) __asm__("FUN_082dd6d4");
int sep082dd790(char *self, const char *s) __asm__("FUN_082ac340");
int c082dd790(char *self, int b) __asm__("FUN_082dd724");
int d082dd790(char *self, int b, void *x, void *y) __asm__("FUN_082ac384");
extern const char s082dd790[] __asm__("s_09473dcc");
extern char x082dd790[] __asm__("d_094741ec");
extern char y082dd790[] __asm__("d_094741c4");
int f082dd790(char *self, int b, unsigned fl) __asm__("FUN_082dd790");
int f082dd790(char *self, int b, unsigned fl)
{
    int r = 0;
    if (fl & 1)
        r = a082dd790(self, *(short *)(self + 4), b) > 0;
    if (fl & 2) {
        if (r)
            sep082dd790(self, s082dd790);
        r = c082dd790(self, b) > 0;
    }
    if (fl & 4) {
        if (r)
            sep082dd790(self, s082dd790);
        d082dd790(self, b, x082dd790, y082dd790);
    }
    return 1;
}

int a082e4a6c(char *self, int k, int b) __asm__("FUN_082e3ee0");
int sep082e4a6c(char *self, const char *s) __asm__("FUN_082ac340");
int c082e4a6c(char *self, int b) __asm__("FUN_082e40e0");
int d082e4a6c(char *self, int b, void *x, void *y) __asm__("FUN_082ac384");
extern const char s082e4a6c[] __asm__("s_09479cc8");
extern char x082e4a6c[] __asm__("d_09479cfc");
extern char y082e4a6c[] __asm__("d_09479cd4");
int f082e4a6c(char *self, int b, unsigned fl) __asm__("FUN_082e4a6c");
int f082e4a6c(char *self, int b, unsigned fl)
{
    int r = 0;
    if (fl & 1)
        r = a082e4a6c(self, *(short *)(self + 4), b) > 0;
    if (fl & 2) {
        if (r)
            sep082e4a6c(self, s082e4a6c);
        r = c082e4a6c(self, b) > 0;
    }
    if (fl & 4) {
        if (r)
            sep082e4a6c(self, s082e4a6c);
        d082e4a6c(self, b, x082e4a6c, y082e4a6c);
    }
    return 1;
}
