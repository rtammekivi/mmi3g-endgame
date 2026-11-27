/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct au_cmd {
    int type;
    union {
        struct { int a; int b; long long c; } i2l;
        float f;
        struct { int a; int b; int c; int d; int e; } i5;
        int a;
    } u;
    int pad[2];
};

struct au_obj;
struct au_vt {
    void *f[5];
    long long (*now)(struct au_obj *);
};
struct au_sub {
    char pad[24];
    long long base;
    long long t;
};
struct au_obj {
    struct au_vt *vt;
    char pad[120];
    struct au_sub sub;
    char pad2[68];
    long long x;
};

int f_080b3220(void *self, struct au_cmd *c) __asm__("FUN_080b3220");
void *f_08168720(void *p) __asm__("FUN_08168720");

int f_080b2b00(void *self) __asm__("FUN_080b2b00");
int f_080b2b20(void *self, int a, int b, long long c) __asm__("FUN_080b2b20");
int f_080b2b60(void *self, float f) __asm__("FUN_080b2b60");
int f_080b2ba0(void *self, int a) __asm__("FUN_080b2ba0");
int f_080b2bc0(void *self, int a, int b, int c, int d, int e) __asm__("FUN_080b2bc0");
int f_080b2c00(void *self, int a, int b, int c, int d, int e) __asm__("FUN_080b2c00");
int f_080b2c40(void *self, int a, int b) __asm__("FUN_080b2c40");
int f_080b2c60(void *self, int a, int b) __asm__("FUN_080b2c60");
int f_080b2c80(void *self, int a) __asm__("FUN_080b2c80");
int f_080b2ca0(void *self, int a) __asm__("FUN_080b2ca0");
int f_080b2cc0(struct au_obj *self) __asm__("FUN_080b2cc0");
void *f_080b2d00(char *self) __asm__("FUN_080b2d00");

int f_080b2b00(void *self)
{
    struct au_cmd c;
    c.type = 0;
    return f_080b3220(self, &c);
}

int f_080b2b20(void *self, int a, int b, long long x)
{
    struct au_cmd c;
    c.type = 1;
    c.u.i2l.a = a;
    c.u.i2l.b = b;
    c.u.i2l.c = x;
    return f_080b3220(self, &c);
}

int f_080b2b60(void *self, float f)
{
    struct au_cmd c;
    c.type = 2;
    c.u.f = f;
    return f_080b3220(self, &c);
}

int f_080b2ba0(void *self, int a)
{
    struct au_cmd c;
    c.type = 3;
    c.u.a = a;
    return f_080b3220(self, &c);
}

int f_080b2bc0(void *self, int a, int b, int x, int d, int e)
{
    struct au_cmd c;
    c.type = 4;
    c.u.i5.a = a;
    c.u.i5.b = b;
    c.u.i5.c = x;
    c.u.i5.d = d;
    c.u.i5.e = e;
    return f_080b3220(self, &c);
}

int f_080b2c00(void *self, int a, int b, int x, int d, int e)
{
    struct au_cmd c;
    c.type = 5;
    c.u.i5.a = a;
    c.u.i5.b = b;
    c.u.i5.c = x;
    c.u.i5.d = d;
    c.u.i5.e = e;
    return f_080b3220(self, &c);
}

int f_080b2c40(void *self, int a, int b)
{
    struct au_cmd c;
    c.type = 6;
    c.u.i5.a = a;
    c.u.i5.b = b;
    return f_080b3220(self, &c);
}

int f_080b2c60(void *self, int a, int b)
{
    struct au_cmd c;
    c.type = 7;
    c.u.i5.a = a;
    c.u.i5.b = b;
    return f_080b3220(self, &c);
}

int f_080b2c80(void *self, int a)
{
    struct au_cmd c;
    c.type = 8;
    c.u.a = a;
    return f_080b3220(self, &c);
}

int f_080b2ca0(void *self, int a)
{
    struct au_cmd c;
    c.type = 9;
    c.u.a = a;
    return f_080b3220(self, &c);
}

int f_080b2cc0(struct au_obj *self)
{
    struct au_sub *q = &self->sub;
    q->t = self->vt->now(self);
    self->sub.base = 0;
    self->x = 0;
    return 1;
}

void *f_080b2d00(char *self)
{
    return f_08168720(self + 12);
}
