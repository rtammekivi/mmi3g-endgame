/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
char *mk08712330(char *, int) __asm__("FUN_08711134");
void send08712330(char *, char *) __asm__("FUN_08093164");
void f08712330(char *self, const int *a, int c) __asm__("FUN_08712330");
void f08712330(char *self, const int *a, int c)
{
    char *m = mk08712330(self, 76);
    int *q = (int *)(m + 0x574);
    q[3] = *a;
    q[4] = c;
    send08712330(self, m);
}
char *mk087123ac(char *, int) __asm__("FUN_08711134");
void send087123ac(char *, char *) __asm__("FUN_08093164");
void f087123ac(char *self, const int *a, int c) __asm__("FUN_087123ac");
void f087123ac(char *self, const int *a, int c)
{
    char *m = mk087123ac(self, 78);
    int *q = (int *)(m + 0x574);
    q[3] = *a;
    q[4] = c;
    send087123ac(self, m);
}
