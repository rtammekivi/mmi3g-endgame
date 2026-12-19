/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S08b14860 {
    const void *vt;
    int a, b, c;
};
extern char d_0977c780[];
char *g08b14860(char *, int) __asm__("FUN_08a6c3e4");
char *h08b14860(char *, char *) __asm__("FUN_08b04d18");
char *f08b14860(char *self, int x, int y, int z) __asm__("FUN_08b14860");
char *f08b14860(char *self, int x, int y, int z)
{
    char *r = g08b14860(self, (*(int (**)(int, int, int))(self + 32))(3, 0, 16));
    if (r) {
        char *o = h08b14860(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08b14860 *s = (S08b14860 *)(o + *(short *)q);
        s->a = z;
        s->vt = d_0977c780;
        s->b = x;
        s->c = y;
    }
    __asm__("" : "+r"(r));
    return r;
}

struct S08b148d4 {
    const void *vt;
    int a, b, c;
};
extern char d_0977c770[];
char *g08b148d4(char *, int) __asm__("FUN_08a6c3e4");
char *h08b148d4(char *, char *) __asm__("FUN_08b04d18");
char *f08b148d4(char *self, int x, int y, int z) __asm__("FUN_08b148d4");
char *f08b148d4(char *self, int x, int y, int z)
{
    char *r = g08b148d4(self, (*(int (**)(int, int, int))(self + 32))(3, 0, 16));
    if (r) {
        char *o = h08b148d4(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08b148d4 *s = (S08b148d4 *)(o + *(short *)q);
        s->a = z;
        s->vt = d_0977c770;
        s->b = x;
        s->c = y;
    }
    __asm__("" : "+r"(r));
    return r;
}

struct S08b14948 {
    const void *vt;
    int a, b, c;
};
extern char d_0977c778[];
char *g08b14948(char *, int) __asm__("FUN_08a6c3e4");
char *h08b14948(char *, char *) __asm__("FUN_08b04d18");
char *f08b14948(char *self, int x, int y, int z) __asm__("FUN_08b14948");
char *f08b14948(char *self, int x, int y, int z)
{
    char *r = g08b14948(self, (*(int (**)(int, int, int))(self + 32))(3, 0, 16));
    if (r) {
        char *o = h08b14948(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08b14948 *s = (S08b14948 *)(o + *(short *)q);
        s->a = z;
        s->vt = d_0977c778;
        s->b = x;
        s->c = y;
    }
    __asm__("" : "+r"(r));
    return r;
}

struct S08b149bc {
    const void *vt;
    int a, b, c;
};
extern char d_0977c768[];
char *g08b149bc(char *, int) __asm__("FUN_08a6c3e4");
char *h08b149bc(char *, char *) __asm__("FUN_08b04d18");
char *f08b149bc(char *self, int x, int y, int z) __asm__("FUN_08b149bc");
char *f08b149bc(char *self, int x, int y, int z)
{
    char *r = g08b149bc(self, (*(int (**)(int, int, int))(self + 32))(4, 0, 16));
    if (r) {
        char *o = h08b149bc(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08b149bc *s = (S08b149bc *)(o + *(short *)q);
        s->a = z;
        s->vt = d_0977c768;
        s->b = x;
        s->c = y;
    }
    __asm__("" : "+r"(r));
    return r;
}

struct S08b14a30 {
    const void *vt;
    int a, b, c;
};
extern char d_0977c760[];
char *g08b14a30(char *, int) __asm__("FUN_08a6c3e4");
char *h08b14a30(char *, char *) __asm__("FUN_08b04d18");
char *f08b14a30(char *self, int x, int y, int z) __asm__("FUN_08b14a30");
char *f08b14a30(char *self, int x, int y, int z)
{
    char *r = g08b14a30(self, (*(int (**)(int, int, int))(self + 32))(5, 0, 16));
    if (r) {
        char *o = h08b14a30(self, r);
        char *q = self;
        __asm__("" : "+r"(q));
        q += 16;
        S08b14a30 *s = (S08b14a30 *)(o + *(short *)q);
        s->a = z;
        s->vt = d_0977c760;
        s->b = x;
        s->c = y;
    }
    __asm__("" : "+r"(r));
    return r;
}
