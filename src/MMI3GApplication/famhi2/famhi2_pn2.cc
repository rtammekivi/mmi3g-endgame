/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S08acfa0c {
    const void *vt;
    int a;
};
extern char d_0977ae94[];
char *g08acfa0c(char *, int) __asm__("FUN_08a6c3e4");
char *h08acfa0c(char *, char *) __asm__("FUN_08b04d18");
char *f08acfa0c(char *self, int a) __asm__("FUN_08acfa0c");
char *f08acfa0c(char *self, int a)
{
    char *r = g08acfa0c(self, 8);
    if (r) {
        char *o = h08acfa0c(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08acfa0c *s = (S08acfa0c *)(o + *(short *)q);
        s->a = a;
        s->vt = d_0977ae94;
    }
    return r;
}

struct S08acfa60 {
    const void *vt;
    int a;
};
extern char d_0977ae8c[];
char *g08acfa60(char *, int) __asm__("FUN_08a6c3e4");
char *h08acfa60(char *, char *) __asm__("FUN_08b04d18");
char *f08acfa60(char *self, int a) __asm__("FUN_08acfa60");
char *f08acfa60(char *self, int a)
{
    char *r = g08acfa60(self, 8);
    if (r) {
        char *o = h08acfa60(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08acfa60 *s = (S08acfa60 *)(o + *(short *)q);
        s->a = a;
        s->vt = d_0977ae8c;
    }
    return r;
}

struct S08ad054c {
    const void *vt;
    int a;
};
extern char d_0977ad84[];
char *g08ad054c(char *, int) __asm__("FUN_08a6c3e4");
char *h08ad054c(char *, char *) __asm__("FUN_08b04d18");
char *f08ad054c(char *self, int a) __asm__("FUN_08ad054c");
char *f08ad054c(char *self, int a)
{
    char *r = g08ad054c(self, 8);
    if (r) {
        char *o = h08ad054c(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08ad054c *s = (S08ad054c *)(o + *(short *)q);
        s->a = a;
        s->vt = d_0977ad84;
    }
    return r;
}

struct S08ad09a0 {
    const void *vt;
    int a;
};
extern char d_0977ad44[];
char *g08ad09a0(char *, int) __asm__("FUN_08a6c3e4");
char *h08ad09a0(char *, char *) __asm__("FUN_08b04d18");
char *f08ad09a0(char *self, int a) __asm__("FUN_08ad09a0");
char *f08ad09a0(char *self, int a)
{
    char *r = g08ad09a0(self, 8);
    if (r) {
        char *o = h08ad09a0(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08ad09a0 *s = (S08ad09a0 *)(o + *(short *)q);
        s->a = a;
        s->vt = d_0977ad44;
    }
    return r;
}
