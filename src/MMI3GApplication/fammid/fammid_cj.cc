/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *get082d50a0(void *a) __asm__("FUN_082cc91c");
void *find082d50a0(void *p) __asm__("FUN_082d5008");
const char *name082d50a0(void *p, void *a) __asm__("FUN_082ee968");
int cmp082d50a0(const char *a, const char *b) __asm__("FUN_0804bcd4");
void lg082d50a0(int lv, const char *s, ...) __asm__("FUN_082aba08");
extern const char d0082d50a0[] __asm__("d_0946c2d0");
extern const char s082d50a0[] __asm__("s_0946c2d4");
extern const char d1082d50a0[] __asm__("d_0946c274");
const char *f082d50a0(void *a) __asm__("FUN_082d50a0");
const char *f082d50a0(void *a)
{
    void *p = find082d50a0(get082d50a0(a));
    if (p) {
        const char *n = name082d50a0(p, a);
        if (cmp082d50a0(n, d0082d50a0) != 0)
            return n;
    }
    lg082d50a0(2, s082d50a0);
    return d1082d50a0;
}

void *get082d5108(void *a) __asm__("FUN_082cc91c");
void *find082d5108(void *p) __asm__("FUN_082d5008");
const char *name082d5108(void *p, void *a) __asm__("FUN_082ee9bc");
int cmp082d5108(const char *a, const char *b) __asm__("FUN_0804bcd4");
void lg082d5108(int lv, const char *s, ...) __asm__("FUN_082aba08");
extern const char d0082d5108[] __asm__("d_0946c2d0");
extern const char s082d5108[] __asm__("s_0946c2ec");
extern const char d1082d5108[] __asm__("d_0946c274");
const char *f082d5108(void *a) __asm__("FUN_082d5108");
const char *f082d5108(void *a)
{
    void *p = find082d5108(get082d5108(a));
    if (p) {
        const char *n = name082d5108(p, a);
        if (cmp082d5108(n, d0082d5108) != 0)
            return n;
    }
    lg082d5108(2, s082d5108);
    return d1082d5108;
}
