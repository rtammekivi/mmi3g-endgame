/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
char *mk087121fc(char *, int) __asm__("FUN_08711134");
int cp087121fc(char *, char *) __asm__("FUN_080641d0");
void snd087121fc(char *, char *) __asm__("FUN_08093164");
void f087121fc(char *self, int a, char *b) __asm__("FUN_087121fc");
void f087121fc(char *self, int a, char *b)
{
    char *m = mk087121fc(self, 70);
    char *q = m + 56;
    *(int *)(q + 0x544) = a;
    cp087121fc(q + 0x540, b);
    snd087121fc(self, m);
}

struct S087122b4 { int a, b; };
char *mk087122b4(char *, int) __asm__("FUN_08711134");
void snd087122b4(char *, char *) __asm__("FUN_08093164");
void f087122b4(char *self, int a, const S087122b4 *b) __asm__("FUN_087122b4");
void f087122b4(char *self, int a, const S087122b4 *b)
{
    char *m = mk087122b4(self, 73);
    char *q = m + 56;
    *(int *)(q + 0x544) = a;
    *(S087122b4 *)(q + 0x1bc + 8) = *b;
    snd087122b4(self, m);
}

char *mk087123f0(char *, int) __asm__("FUN_08711134");
int cp087123f0(char *, char *) __asm__("FUN_080641d0");
void snd087123f0(char *, char *) __asm__("FUN_08093164");
void f087123f0(char *self, const int *a, int b, char *c) __asm__("FUN_087123f0");
void f087123f0(char *self, const int *a, int b, char *c)
{
    char *m = mk087123f0(self, 79);
    char *q = m + 56;
    *(int *)(q + 0x548) = *a;
    *(int *)(q + 0x118) = b;
    cp087123f0(q + 0x540, c);
    snd087123f0(self, m);
}
