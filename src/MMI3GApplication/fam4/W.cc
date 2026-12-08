/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g086ce97c(char *) __asm__("FUN_0809d03c");
void f086ce97c(char *self, int *out) __asm__("FUN_086ce97c");
void f086ce97c(char *self, int *out)
{
    char *b = self + 64;
    char *q = *(char **)(b + 28) + 2880;
    __asm__("" : "+r"(q));
    *out = g086ce97c(q + 448);
}

int g086cf1b8(char *) __asm__("FUN_0809d514");
void f086cf1b8(char *self, int *out) __asm__("FUN_086cf1b8");
void f086cf1b8(char *self, int *out)
{
    char *b = self + 64;
    char *q = *(char **)(b + 28) + 1864;
    __asm__("" : "+r"(q));
    *out = g086cf1b8(q + 424);
}
