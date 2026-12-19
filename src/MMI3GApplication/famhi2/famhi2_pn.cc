/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S08acf870 {
    const void *vt;
    int a, b, c;
};
extern char d_0977aeb4[];
char *g08acf870(char *, int) __asm__("FUN_08a6c3e4");
char *h08acf870(char *, char *) __asm__("FUN_08b04d18");
char *f08acf870(char *self, int a, int b, int c) __asm__("FUN_08acf870");
char *f08acf870(char *self, int a, int b, int c)
{
    char *r = g08acf870(self, 108);
    if (r) {
        char *o = h08acf870(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08acf870 *s = (S08acf870 *)(o + *(short *)q);
        s->a = a;
        s->vt = d_0977aeb4;
        s->b = b;
        s->c = c;
    }
    return r;
}

struct S08acf8d4 {
    const void *vt;
    int a, b, c;
};
extern char d_0977aeac[];
char *g08acf8d4(char *, int) __asm__("FUN_08a6c3e4");
char *h08acf8d4(char *, char *) __asm__("FUN_08b04d18");
char *f08acf8d4(char *self, int a, int b, int c) __asm__("FUN_08acf8d4");
char *f08acf8d4(char *self, int a, int b, int c)
{
    char *r = g08acf8d4(self, 20);
    if (r) {
        char *o = h08acf8d4(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08acf8d4 *s = (S08acf8d4 *)(o + *(short *)q);
        s->a = a;
        s->vt = d_0977aeac;
        s->b = b;
        s->c = c;
    }
    return r;
}

struct S08ad00ec {
    const void *vt;
    int a, b, c;
};
extern char d_0977add4[];
char *g08ad00ec(char *, int) __asm__("FUN_08a6c3e4");
char *h08ad00ec(char *, char *) __asm__("FUN_08b04d18");
char *f08ad00ec(char *self, int a, int b, int c) __asm__("FUN_08ad00ec");
char *f08ad00ec(char *self, int a, int b, int c)
{
    char *r = g08ad00ec(self, 16);
    if (r) {
        char *o = h08ad00ec(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08ad00ec *s = (S08ad00ec *)(o + *(short *)q);
        s->a = a;
        s->vt = d_0977add4;
        s->b = b;
        s->c = c;
    }
    return r;
}

struct S08ad0150 {
    const void *vt;
    int a, b, c;
};
extern char d_0977adcc[];
char *g08ad0150(char *, int) __asm__("FUN_08a6c3e4");
char *h08ad0150(char *, char *) __asm__("FUN_08b04d18");
char *f08ad0150(char *self, int a, int b, int c) __asm__("FUN_08ad0150");
char *f08ad0150(char *self, int a, int b, int c)
{
    char *r = g08ad0150(self, 16);
    if (r) {
        char *o = h08ad0150(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08ad0150 *s = (S08ad0150 *)(o + *(short *)q);
        s->a = a;
        s->vt = d_0977adcc;
        s->b = b;
        s->c = c;
    }
    return r;
}

struct S08ad01b4 {
    const void *vt;
    int a, b, c;
};
extern char d_0977adc4[];
char *g08ad01b4(char *, int) __asm__("FUN_08a6c3e4");
char *h08ad01b4(char *, char *) __asm__("FUN_08b04d18");
char *f08ad01b4(char *self, int a, int b, int c) __asm__("FUN_08ad01b4");
char *f08ad01b4(char *self, int a, int b, int c)
{
    char *r = g08ad01b4(self, 16);
    if (r) {
        char *o = h08ad01b4(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08ad01b4 *s = (S08ad01b4 *)(o + *(short *)q);
        s->a = a;
        s->vt = d_0977adc4;
        s->b = b;
        s->c = c;
    }
    return r;
}
