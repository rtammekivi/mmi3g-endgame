/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
char *mk08711920(char *, int) __asm__("FUN_08711134");
void send08711920(char *, char *) __asm__("FUN_08093164");
void f08711920(char *self, const int *a) __asm__("FUN_08711920");
void f08711920(char *self, const int *a)
{
    char *m = mk08711920(self, 2);
    struct S { int a, b; };
    S *q = (S *)(m + 0x1f4);
    q[1] = *(const S *)a;
    send08711920(self, m);
}
char *mk0871195c(char *, int) __asm__("FUN_08711134");
void send0871195c(char *, char *) __asm__("FUN_08093164");
void f0871195c(char *self, const int *a) __asm__("FUN_0871195c");
void f0871195c(char *self, const int *a)
{
    char *m = mk0871195c(self, 32);
    struct S { int a, b; };
    S *q = (S *)(m + 0x1f4);
    q[1] = *(const S *)a;
    send0871195c(self, m);
}
