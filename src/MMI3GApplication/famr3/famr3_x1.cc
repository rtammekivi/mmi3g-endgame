/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void g1086c2f08(char *, int, int, int) __asm__("FUN_08094130");
char *g2086c2f08(char *, int) __asm__("FUN_086c2d6c");
void g4086c2f08(char *, char *) __asm__("FUN_08093164");
int f086c2f08(char *self, int a, unsigned char b, unsigned char c) __asm__("FUN_086c2f08");
int f086c2f08(char *self, int a, unsigned char b, unsigned char c)
{
    unsigned char v[2];
    *v = b;
    v[1] = c;
    g1086c2f08(self, -2147483646, ++*(int *)(self + 16), a);
    char *o = g2086c2f08(self, 1);
    o[73] = v[0];
    o[74] = c;
    *(int *)(o + 52) = *(int *)(self + 16);
    g4086c2f08(self, o);
    return *(int *)(self + 16);
}

void g1086c2f74(char *, int, int, int) __asm__("FUN_08094130");
char *g2086c2f74(char *, int) __asm__("FUN_086c2d6c");
void g4086c2f74(char *, char *) __asm__("FUN_08093164");
int f086c2f74(char *self, int a, unsigned char b, unsigned char c) __asm__("FUN_086c2f74");
int f086c2f74(char *self, int a, unsigned char b, unsigned char c)
{
    unsigned char v[2];
    *v = b;
    v[1] = c;
    g1086c2f74(self, -2147483645, ++*(int *)(self + 16), a);
    char *o = g2086c2f74(self, 2);
    o[73] = v[0];
    o[74] = c;
    *(int *)(o + 52) = *(int *)(self + 16);
    g4086c2f74(self, o);
    return *(int *)(self + 16);
}

void g1086c2fe0(char *, int, int, int) __asm__("FUN_08094130");
char *g2086c2fe0(char *, int) __asm__("FUN_086c2d6c");
void g4086c2fe0(char *, char *) __asm__("FUN_08093164");
int f086c2fe0(char *self, int a, unsigned char b, unsigned char c) __asm__("FUN_086c2fe0");
int f086c2fe0(char *self, int a, unsigned char b, unsigned char c)
{
    unsigned char v[2];
    *v = b;
    v[1] = c;
    g1086c2fe0(self, -2147483644, ++*(int *)(self + 16), a);
    char *o = g2086c2fe0(self, 3);
    o[73] = v[0];
    o[74] = c;
    *(int *)(o + 52) = *(int *)(self + 16);
    g4086c2fe0(self, o);
    return *(int *)(self + 16);
}
