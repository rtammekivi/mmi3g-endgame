/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct S08706254 { short a; int b; int c; };
void f08706254(S08706254 *d, const S08706254 *s) __asm__("FUN_08706254");
void f08706254(S08706254 *d, const S08706254 *s)
{
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
}

extern char vt08727da8[] __asm__("d_09a31390");
void f08727da8(char **self) __asm__("FUN_08727da8");
void f08727da8(char **self)
{
    self[0] = vt08727da8;
    self[2] = vt08727da8;
}

extern char vt08738ff0[] __asm__("d_09a31390");
void f08738ff0(char **self) __asm__("FUN_08738ff0");
void f08738ff0(char **self)
{
    self[4] = vt08738ff0;
    self[6] = vt08738ff0;
    self[7] = vt08738ff0;
}

void g0873ee88(char *, int) __asm__("FUN_0873edfc");
void f0873ee88(char *self, int a, int b) __asm__("FUN_0873ee88");
void f0873ee88(char *self, int a, int b)
{
    g0873ee88(self, (a << 8) | b);
}

void f08749bd4(char *self, int a) __asm__("FUN_08749bd4");
void f08749bd4(char *self, int a)
{
    *(int *)(self + 152) = a;
}

void g0872efc8(char *, int) __asm__("FUN_0872eca8");
void f0872efc8(char *self, int a) __asm__("FUN_0872efc8");
void f0872efc8(char *self, int a)
{
    *(int *)(self + 232) = a;
    g0872efc8(self, 0xc0000002);
}

void g08710638(char *, int) __asm__("FUN_0870ea00");
void f08710638(char *self, const int &a) __asm__("FUN_08710638");
void f08710638(char *self, const int &a)
{
    *(int *)(self + 0x314) = a;
    g08710638(self, 0xc0000019);
}

void g0872ef20(char *, int) __asm__("FUN_0872eca8");
void f0872ef20(char *self, const int &a) __asm__("FUN_0872ef20");
void f0872ef20(char *self, const int &a)
{
    *(int *)(self + 0x110) = a;
    g0872ef20(self, 0xc0000006);
}
