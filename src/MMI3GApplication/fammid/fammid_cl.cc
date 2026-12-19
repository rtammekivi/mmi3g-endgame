/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void lg082abd6c(int lv, const char *s, ...) __asm__("FUN_082aba08");
int chk082abd6c() __asm__("FUN_082aba40");
extern const char s082abd6c[] __asm__("d_09461a8c");
extern char *G082abd6c __asm__("d_09a32e48");
int f082abd6c(void *a, int *b) __asm__("FUN_082abd6c");
int f082abd6c(void *a, int *b)
{
    int tmp;
    int *volatile q = b ? b : &tmp;
    lg082abd6c(0, s082abd6c);
    int (*fp)(void *, int *) = *(int (**)(void *, int *))(G082abd6c + 8);
    if (fp) {
        int r = fp(a, q);
        if (!chk082abd6c())
            return r;
    }
    return 0;
}

void lg082abdcc(int lv, const char *s, ...) __asm__("FUN_082aba08");
int chk082abdcc() __asm__("FUN_082aba40");
extern const char s082abdcc[] __asm__("d_09461a8c");
extern char *G082abdcc __asm__("d_09a32e48");
int f082abdcc(void *a, int *b) __asm__("FUN_082abdcc");
int f082abdcc(void *a, int *b)
{
    int tmp;
    int *volatile q = b ? b : &tmp;
    lg082abdcc(0, s082abdcc);
    int (*fp)(void *, int *) = *(int (**)(void *, int *))(G082abdcc + 12);
    if (fp) {
        int r = fp(a, q);
        if (!chk082abdcc())
            return r;
    }
    return 0;
}
