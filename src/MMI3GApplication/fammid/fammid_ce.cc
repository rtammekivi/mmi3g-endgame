/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void lg08304f58(char *p, int lv, const char *s, int a, int b) __asm__("FUN_08df1e54");
extern const char s08304f58[] __asm__("s_09486234");
void f08304f58(char *self) __asm__("FUN_08304f58");
void f08304f58(char *self)
{
    unsigned char *p = *(unsigned char **)(self + 296) + 280;
    unsigned char *q = (unsigned char *)self + 404;
    int a = *p;
    int b = *q;
    if (a != b) {
        lg08304f58(self + 380, 2, s08304f58, b, a);
        *q = *p;
    }
}

void lg08304fac(char *p, int lv, const char *s, int a, int b) __asm__("FUN_08df1e54");
extern const char s08304fac[] __asm__("s_09486248");
void f08304fac(char *self) __asm__("FUN_08304fac");
void f08304fac(char *self)
{
    unsigned char *p = *(unsigned char **)(self + 296) + 281;
    unsigned char *q = (unsigned char *)self + 405;
    int a = *p;
    int b = *q;
    if (a != b) {
        lg08304fac(self + 380, 2, s08304fac, b, a);
        *q = *p;
    }
}
