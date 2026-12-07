/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const char file0835[] __asm__("s_09491678");

void c0835216c(char *self, char *a) __asm__("FUN_0835216c");
void c08352028(char *self, char *a) __asm__("FUN_08352028");
void c08351ee4(char *self, char *a) __asm__("FUN_08351ee4");
extern const char msg083522bc[] __asm__("s_094917ac");
void f083522bc(char *self, char *a) __asm__("FUN_083522bc");

void f083522bc(char *self, char *a)
{
    switch (*(int *)(a + 20)) {
    case 0:
        c0835216c(self, a);
        break;
    case 1:
        c08352028(self, a);
        break;
    case 2:
        c08351ee4(self, a);
        break;
    default:
        hbErrorMsg(1955, file0835, msg083522bc);
        break;
    }
}

int chk080949b0(char *a, char *b) __asm__("FUN_080949b0");
void c08352c10(char *self) __asm__("FUN_08352c10");
extern const char msg08352d80[] __asm__("s_094918dc");
void f08352d80(char *self, char *p) __asm__("FUN_08352d80");

void f08352d80(char *self, char *p)
{
    if (chk080949b0(*(char **)(p + 20), self + 116))
        c08352c10(self);
    else
        hbErrorMsg(1931, file0835, msg08352d80);
}

int a0809d088(char *p, int flag) __asm__("FUN_0809d088");
void b0809b566(char *p, int z) __asm__("FUN_0809b566");
int f08359b90(char *self, int flag) __asm__("FUN_08359b90");

int f08359b90(char *self, int flag)
{
    int r = a0809d088(self + 0x1a8, (unsigned char)flag);
    if (r)
        b0809b566(self + 0x178, 0);
    return r;
}

typedef void (*VF1)(char *, int);
char *x084ec2a4(char *a) __asm__("FUN_084ec2a4");
int y0809e6ec(char *a) __asm__("FUN_0809e6ec");
void f0835e578(char *self) __asm__("FUN_0835e578");

void f0835e578(char *self)
{
    char *x = x084ec2a4(*(char **)(self + 16));
    int v = y0809e6ec(x + 0x1a8);
    char *o = *(char **)(self + 8);
    (*(VF1 *)(*(char **)o + 32))(o, v ^ 1);
}

char *x084ec678(char *a) __asm__("FUN_084ec678");
int y0835e150(char *a, int m) __asm__("FUN_0835e150");
void z08c6d43a(char *a) __asm__("FUN_08c6d43a");
void f0835e358(char *self, int *p) __asm__("FUN_0835e358");

void f0835e358(char *self, int *p)
{
    int m;
    switch (*p) {
    case 0:
        m = 0;
        break;
    case 1:
        m = 1;
        break;
    case 2:
        m = 2;
        break;
    default:
        m = 1;
        break;
    }
    y0835e150(x084ec678(*(char **)(self + 16)), m);
    z08c6d43a(x084ec678(*(char **)(self + 16)));
}

void a0835f96c(char *self) __asm__("FUN_0835f96c");
void b0835f654(char *self) __asm__("FUN_0835f654");
void f0835fa64(char *self, int *p) __asm__("FUN_0835fa64");

struct S0835fa64 {
    char m_pad[0x14c];
    int m_14c;
};

void f0835fa64(char *self, int *p)
{
    if (*p)
        (*(void (**)(char *))(*(char **)self + 32))(self);
    if ((*(S0835fa64 **)(self + 4))->m_14c)
        a0835f96c(self);
    else
        b0835f654(self);
}

char *x084ec240(char *a) __asm__("FUN_084ec240");
char *x084ec2e0(char *a) __asm__("FUN_084ec2e0");
int y084e15dc(char *a) __asm__("FUN_084e15dc");
void f08362c94(char *self) __asm__("FUN_08362c94");

void f08362c94(char *self)
{
    if (!(*(S0835fa64 **)(self + 8))->m_14c) {
        y084e15dc(x084ec240(*(char **)(self + 16)));
        z08c6d43a(x084ec240(*(char **)(self + 16)));
    }
}

typedef void (*VF2)(char *, int *);
char *x084ec560(char *a) __asm__("FUN_084ec560");
void f0835cb54(char *self, int *p) __asm__("FUN_0835cb54");

void f0835cb54(char *self, int *p)
{
    int v = *p;
    int l[2];
    if (v) {
        l[0] = y0809e6ec(x084ec560(*(char **)(self + 20)) + 0x1a8);
        char *o = *(char **)(self + 12);
        (*(VF2 *)(*(char **)o + 124 + 28))(o, &l[0]);
    } else {
        char *o = *(char **)(self + 12);
        char *vt = *(char **)o;
        l[1] = v;
        (*(VF2 *)(vt + 124 + 28))(o, &l[1]);
    }
}

void base083659(char *self) __asm__("FUN_080753b4");
void del0807e414(char *self) __asm__("FUN_0807e414");
extern char vt08365414[] __asm__("d_09494680");
void d08365414(char *self) __asm__("FUN_08365414");

void d08365414(char *self)
{
    *(char **)self = vt08365414;
    char *p = *(char **)(self + 20);
    if (p)
        (*(void (**)(char *))(*(char **)p + 4))(p);
    base083659(self);
    del0807e414(self);
}

int a080641d0(char *p) __asm__("FUN_080641d0");
void b083489d4(char *p) __asm__("FUN_083489d4");
struct S083647d8 {
    char m_pad[0x630];
    char *m_630;
};
struct T083647d8 {
    char m_pad[0x27c];
    S083647d8 *m_27c;
};
void f083647d8(char *self) __asm__("FUN_083647d8");

void f083647d8(char *self)
{
    a080641d0(self + 0x280);
    S083647d8 *b = ((T083647d8 *)self)->m_27c;
    short v = *(short *)(b->m_630 + 6);
    int ne = v != 0x7fff;
    if (ne)
        b083489d4((char *)b);
}

typedef void (*VF3)(char *, int);
char *x084ec68c(char *a) __asm__("FUN_084ec68c");
int y0809baa4(char *a) __asm__("FUN_0809baa4");
void c0807dd08(char *a) __asm__("FUN_0807dd08");
void d0807d524(char *a) __asm__("FUN_0807d524");
void f0835cca0(char *self, int *p) __asm__("FUN_0835cca0");

void f0835cca0(char *self, int *p)
{
    char l[24];
    if (*p) {
        int r = y0809baa4(x084ec68c(*(char **)(self + 20)) + 0x1a8);
        char *o = *(char **)(self + 12);
        (*(VF3 *)(*(char **)o + 124 + 36))(o, r);
    } else {
        char *o = *(char **)(self + 12);
        char *tab = *(char **)o + 124;
        c0807dd08(l);
        (*(VF2 *)(tab + 36))(o, (int *)l);
        d0807d524(l);
    }
}

int y08c66730(char *a) __asm__("FUN_08c66730");
int w08049910(char *a, int *b, int n) __asm__("FUN_08049910");
int z08c6d43a_i(char *a) __asm__("FUN_08c6d43a");
void f08362b28(char *self) __asm__("FUN_08362b28");

void f08362b28(char *self)
{
    int l[5];
    char *o = *(char **)(self + 12);
    char *vt = *(char **)o;
    l[4] = 1;
    (*(VF2 *)(vt + 24))(o, &l[4]);
    y08c66730(x084ec2e0(*(char **)(self + 16)));
    z08c6d43a_i(x084ec2e0(*(char **)(self + 16)));
    l[0] = 4;
    w08049910(*(char **)(self + 8) + 0x954, l, 16);
}

char *x084ec2b8(char *a) __asm__("FUN_084ec2b8");
int y0809d03c(char *a) __asm__("FUN_0809d03c");
int z0835dff0(char *a, int m) __asm__("FUN_0835dff0");
int t08c6d43a(char *a) __asm__("FUN_08c6d43a");
void f0835e2e4(char *self, int *p) __asm__("FUN_0835e2e4");
void f0835f348(char *self) __asm__("FUN_0835f348");

void f0835e2e4(char *self, int *p)
{
    int m;
    switch (*p) {
    case 1:
        m = 0;
        break;
    case 2:
        m = 4;
        break;
    case 3:
        m = 2;
        break;
    default:
        m = y0809d03c(x084ec2b8(*(char **)(self + 16)) + 0x1a8);
        break;
    }
    z0835dff0(x084ec2b8(*(char **)(self + 16)), m);
    t08c6d43a(x084ec2b8(*(char **)(self + 16)));
}

struct S0835f348 {
    char m_pad[0x9f0];
    int m_9f0;
};

void f0835f348(char *self)
{
    int m;
    switch ((*(S0835f348 **)(self + 4))->m_9f0) {
    case 1:
        m = 0;
        break;
    case 2:
        m = 4;
        break;
    case 3:
        m = 2;
        break;
    default:
        m = y0809d03c(x084ec2b8(*(char **)(self + 12)) + 0x1a8);
        break;
    }
    z0835dff0(x084ec2b8(*(char **)(self + 12)), m);
    t08c6d43a(x084ec2b8(*(char **)(self + 12)));
}

char *x084ec218(char *a) __asm__("FUN_084ec218");
int a0835dee8(char *a, int m) __asm__("FUN_0835dee8");
int b0835df40(char *a, int m) __asm__("FUN_0835df40");
int c084e0f4c(char *a) __asm__("FUN_084e0f4c");
void f0835e4b8(char *self, int *p) __asm__("FUN_0835e4b8");

void f0835e4b8(char *self, int *p)
{
    a0835dee8(x084ec218(*(char **)(self + 16)), 0);
    switch (*p) {
    case 0:
        b0835df40(x084ec218(*(char **)(self + 16)), 0);
        break;
    case 1:
        b0835df40(x084ec218(*(char **)(self + 16)), 2);
        break;
    }
    c084e0f4c(x084ec218(*(char **)(self + 16)));
    t08c6d43a(x084ec218(*(char **)(self + 16)));
}

int f0835a3b0(char *self, int flag) __asm__("FUN_0835a3b0");

int f0835a3b0(char *self, int flag)
{
    int r = a0809d088(self + 0x1a8, (unsigned char)flag);
    if (r)
        b0809b566(self + 0x178, 0);
    return r;
}

char *x084ec36c(char *a) __asm__("FUN_084ec36c");
int y08359ae0(char *a, int m) __asm__("FUN_08359ae0");
void f0835c658(char *self, int *p) __asm__("FUN_0835c658");

void f0835c658(char *self, int *p)
{
    int m = 0;
    switch (*p) {
    case 1:
        m = 0;
        break;
    case 2:
        m = 1;
        break;
    case 3:
        m = 2;
        break;
    case 4:
        m = 4;
        break;
    case 5:
        m = 5;
        break;
    case 6:
        m = 6;
        break;
    case 7:
        m = 7;
        break;
    case 8:
        m = 8;
        break;
    case 9:
        m = 9;
        break;
    case 10:
        m = 10;
        break;
    case 11:
        m = 11;
        break;
    }
    y08359ae0(x084ec36c(*(char **)(self + 20)), m);
    t08c6d43a(x084ec36c(*(char **)(self + 20)));
}

void err0807eea8(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");
extern const char file0835e5b4[] __asm__("s_09493618");
extern const char msg0835e5b4[] __asm__("s_09493634");
void f0835e5b4(char *self) __asm__("FUN_0835e5b4");

void f0835e5b4(char *self)
{
    int l = 0;
    switch (y0809d03c(x084ec2b8(*(char **)(self + 16)) + 0x1a8)) {
    case 0:
        l = 1;
        break;
    case 4:
        l = 2;
        break;
    case 2:
        l = 3;
        break;
    default:
        err0807eea8(245, file0835e5b4, msg0835e5b4);
        break;
    }
    char *o = *(char **)(self + 8);
    (*(VF2 *)(*(char **)o + 64 + 8))(o, &l);
}
