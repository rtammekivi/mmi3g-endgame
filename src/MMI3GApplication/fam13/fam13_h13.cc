/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
char *mk087126a4(char *, int) __asm__("FUN_08711134");
int cp087126a4(char *, char *) __asm__("FUN_080641d0");
void snd087126a4(char *, char *) __asm__("FUN_08093164");
void f087126a4(char *self, const int *a, char *b) __asm__("FUN_087126a4");
void f087126a4(char *self, const int *a, char *b)
{
    char *m = mk087126a4(self, 89);
    char *q = m + 56;
    *(int *)(q + 0x330) = *a;
    cp087126a4(q + 0x324, b);
    snd087126a4(self, m);
}
