/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
typedef void (*VF2)(char *, int *);

struct R {
    int m_v;
    char m_f;
};
void rctor(R *r) __asm__("FUN_08f6ca14");
char *x084ec678(char *a) __asm__("FUN_084ec678");
int y0809d03c(char *a) __asm__("FUN_0809d03c");
int y0809baa4(char *a) __asm__("FUN_0809baa4");
int s0805e960(int a, char *b) __asm__("FUN_0805e960");
void f0835e63c(char *self) __asm__("FUN_0835e63c");

void f0835e63c(char *self)
{
    R r;
    rctor(&r);
    switch (y0809d03c(x084ec678(*(char **)(self + 16)) + 0x1a8)) {
    case 0:
        r.m_v = 0;
        break;
    case 2:
        r.m_v = 2;
        break;
    case 1:
        r.m_v = 1;
        break;
    default:
        r.m_v = 1;
        break;
    }
    s0805e960(y0809baa4(x084ec678(*(char **)(self + 16)) + 0x1c0), &r.m_f);
    char *o = *(char **)(self + 8);
    (*(VF2 *)(*(char **)o + 64 + 16))(o, (int *)&r);
}

struct S0835e710 {
    char m_pad[0x14c];
    int m_14c;
};
char *x084ec5ec(char *a) __asm__("FUN_084ec5ec");
char *x084ec4c0(char *a) __asm__("FUN_084ec4c0");
void f0835e710(char *self) __asm__("FUN_0835e710");

void f0835e710(char *self)
{
    int l = 0;
    if ((*(S0835e710 **)(self + 4))->m_14c) {
        switch (y0809d03c(x084ec5ec(*(char **)(self + 16)) + 0x1a8)) {
        case 1:
            l = 2;
            break;
        case 2:
            l = 3;
            break;
        case 0:
            l = 1;
            break;
        default:
            break;
        }
    } else {
        switch (y0809d03c(x084ec4c0(*(char **)(self + 16)) + 0x1a8)) {
        case 0:
            l = 2;
            break;
        case 1:
            l = 1;
            break;
        default:
            break;
        }
    }
    char *o = *(char **)(self + 12);
    (*(VF2 *)(*(char **)o + 16))(o, &l);
}

typedef void (*VF2b)(char *, int *);
char *x084ec3a8(char *a) __asm__("FUN_084ec3a8");
char *x084ec3d0(char *a) __asm__("FUN_084ec3d0");
void f08360338(char *self) __asm__("FUN_08360338");
void f083606c4(char *self) __asm__("FUN_083606c4");

void f08360338(char *self)
{
    int l = 0;
    switch (y0809d03c(x084ec3a8(*(char **)(self + 16)) + 0x1a8)) {
    case 0:
        l = 0;
        break;
    case 1:
        l = 1;
        break;
    case 2:
        l = 2;
        break;
    default:
        break;
    }
    char *o = *(char **)(self + 8);
    (*(VF2b *)(*(char **)o + 64 + 24))(o, &l);
}

void f083606c4(char *self)
{
    int l = 0;
    switch (y0809d03c(x084ec3d0(*(char **)(self + 16)) + 0x1a8)) {
    case 0:
        l = 0;
        break;
    case 1:
        l = 1;
        break;
    case 2:
        l = 2;
        break;
    default:
        break;
    }
    char *o = *(char **)(self + 8);
    (*(VF2b *)(*(char **)o + 64 + 32))(o, &l);
}

struct P2 {
    int m_a;
    int m_b;
};
void pctor(P2 *r) __asm__("FUN_08f6cbb0");
void pdtor(P2 *r) __asm__("FUN_08f6cc00");
char *x084ec330(char *a) __asm__("FUN_084ec330");
int y08c57118(char *a) __asm__("FUN_08c57118");
void a080641d0(void *p, int v) __asm__("FUN_080641d0");
void f0836045c(char *self) __asm__("FUN_0836045c");

void f0836045c(char *self)
{
    P2 r;
    pctor(&r);
    a080641d0(&r, y08c57118(x084ec330(*(char **)(self + 16)) + 0x1d8));
    a080641d0(&r.m_b, y08c57118(x084ec330(*(char **)(self + 16)) + 0x1a8));
    char *o = *(char **)(self + 8);
    (*(VF2b *)(*(char **)o + 64 + 12))(o, (int *)&r);
    pdtor(&r);
}

int z08c6d43a(char *a) __asm__("FUN_08c6d43a");
int a0835e0f8(char *a, int m) __asm__("FUN_0835e0f8");
void b0835e0a0(char *a, int m) __asm__("FUN_0835e0a0");
void f0835e3fc(char *self, int *p) __asm__("FUN_0835e3fc");

void f0835e3fc(char *self, int *p)
{
    if ((*(S0835e710 **)(self + 4))->m_14c) {
        switch (*p) {
        case 2:
            a0835e0f8(x084ec5ec(*(char **)(self + 16)), 1);
            break;
        case 3:
            a0835e0f8(x084ec5ec(*(char **)(self + 16)), 2);
            break;
        default:
            a0835e0f8(x084ec5ec(*(char **)(self + 16)), 0);
            break;
        }
        z08c6d43a(x084ec5ec(*(char **)(self + 16)));
    } else {
        if (*p == 2)
            b0835e0a0(x084ec4c0(*(char **)(self + 16)), 0);
        else
            b0835e0a0(x084ec4c0(*(char **)(self + 16)), 1);
        z08c6d43a(x084ec4c0(*(char **)(self + 16)));
    }
}

struct T52 {
    char m_pad[48];
    int m_48;
};
void tctor(T52 *t, int a, unsigned short b, const char *s, int, int, int, int, int, int, int, int) __asm__("FUN_08f6cb10");
int tcall(T52 *t, char *o, int *f) __asm__("FUN_08f6cc7c");
void tdtor(T52 *t) __asm__("FUN_08f6cb98");
void c08364828(char *o) __asm__("FUN_08364828");
char *x084ec240(char *a) __asm__("FUN_084ec240");
char *x084ec2b8(char *a) __asm__("FUN_084ec2b8");
int y0809d514(char *a) __asm__("FUN_0809d514");
int y0809d2a8(char *a) __asm__("FUN_0809d2a8");
extern const char s0836d68[] __asm__("s_09493aa8");
void f08361d68(char *self, int *p) __asm__("FUN_08361d68");

void f08361d68(char *self, int *p)
{
    if (*p == 0) {
        c08364828(*(char **)(self + 12));
        return;
    }
    T52 t;
    int a = y0809d514(x084ec240(*(char **)(self + 16)) + 0x1f4);
    int b = y0809d2a8(x084ec240(*(char **)(self + 16)) + 0x224);
    tctor(&t, a, b, s0836d68, 0, 0, 0, 0, 0, 0, 0, 0);
    t.m_48 = y0809d03c(x084ec2b8(*(char **)(self + 16)) + 0x1a8) != 0;
    if (tcall(&t, *(char **)(self + 12) + 112, &t.m_48))
        c08364828(*(char **)(self + 12));
    tdtor(&t);
}

struct T48 {
    char m_pad[48];
};
void uctor(T48 *t, int a, unsigned short b, int c, unsigned char d, int e0, int e1, int e7, unsigned char f, unsigned char g, int, int) __asm__("FUN_08f6cabc");
void udtor(T48 *t) __asm__("FUN_08f6cb98");
int y08c57118(char *a) __asm__("FUN_08c57118");
int y08c58078(char *a, int k) __asm__("FUN_08c58078");
void f0836020c(char *self) __asm__("FUN_0836020c");

void f0836020c(char *self)
{
    T48 t;
    int a = y0809d514(x084ec240(*(char **)(self + 16)) + 0x1f4);
    unsigned short b = y0809d2a8(x084ec240(*(char **)(self + 16)) + 0x224);
    int c = y08c57118(x084ec240(*(char **)(self + 16)) + 0x1ac);
    unsigned char d = y0809d03c(x084ec240(*(char **)(self + 16)) + 0x1dc);
    int e0 = y08c58078(x084ec240(*(char **)(self + 16)) + 0x23c, 0);
    int e1 = y08c58078(x084ec240(*(char **)(self + 16)) + 0x23c, 1);
    int e7 = y08c58078(x084ec240(*(char **)(self + 16)) + 0x23c, 7);
    unsigned char f = y0809d03c(x084ec240(*(char **)(self + 16)) + 0x260);
    unsigned char g = y0809d03c(x084ec240(*(char **)(self + 16)) + 0x20c);
    uctor(&t, a, b, c, d, e0, e1, e7, f, g, 0, 0);
    char *o = *(char **)(self + 8);
    (*(VF2b *)(*(char **)o + 64 + 28))(o, (int *)&t);
    udtor(&t);
}

struct S08362350 {
    char m_pad[0x12c];
    int m_12c;
};
char *x084ec344(char *a) __asm__("FUN_084ec344");
char *x084ec27c(char *a) __asm__("FUN_084ec27c");
int a08361164(char *a, int v) __asm__("FUN_08361164");
int a083611a4(char *a, int v) __asm__("FUN_083611a4");
int a0836110c(char *a, int v) __asm__("FUN_0836110c");
void f08362350(char *self, int *p) __asm__("FUN_08362350");

void f08362350(char *self, int *p)
{
    if ((*(S08362350 **)(self + 8))->m_12c) {
        a08361164(x084ec344(*(char **)(self + 16)), 0);
        a083611a4(x084ec344(*(char **)(self + 16)), *p);
        z08c6d43a(x084ec344(*(char **)(self + 16)));
    } else {
        a0836110c(x084ec27c(*(char **)(self + 16)), *p);
        z08c6d43a(x084ec27c(*(char **)(self + 16)));
    }
}

struct Q0836223c {
    int m_pad[10];
    int m_28;
    int m_2c;
};
struct S0836223c {
    char m_pad[0x100];
    Q0836223c m_100;
};
char *x084ec2a4(char *a) __asm__("FUN_084ec2a4");
char *x084ec268(char *a) __asm__("FUN_084ec268");
int y0809e6ec(char *a) __asm__("FUN_0809e6ec");
int a083610b4(char *a, unsigned short v) __asm__("FUN_083610b4");
void f0836223c(char *self, int *p) __asm__("FUN_0836223c");

void f0836223c(char *self, int *p)
{
    Q0836223c *q = &(*(S0836223c **)(self + 8))->m_100;
    if (q->m_2c) {
        if (q->m_28 == 0 && y0809e6ec(x084ec2a4(*(char **)(self + 16)) + 0x1a8) == 0)
            a08361164(x084ec344(*(char **)(self + 16)), 0);
        else
            a08361164(x084ec344(*(char **)(self + 16)), (unsigned short)p[1]);
        a083611a4(x084ec344(*(char **)(self + 16)), *p);
        z08c6d43a(x084ec344(*(char **)(self + 16)));
    } else {
        if (p[1] == 0 || (q->m_28 == 0 && y0809e6ec(x084ec2a4(*(char **)(self + 16)) + 0x1a8) == 0)) {
            a0836110c(x084ec27c(*(char **)(self + 16)), *p);
            z08c6d43a(x084ec27c(*(char **)(self + 16)));
        } else {
            a083610b4(x084ec268(*(char **)(self + 16)), (unsigned short)p[1]);
            z08c6d43a(x084ec268(*(char **)(self + 16)));
        }
    }
}

char *x084ec254(char *a) __asm__("FUN_084ec254");
int a0836105c(char *a, int v) __asm__("FUN_0836105c");
void f08362b94(char *self) __asm__("FUN_08362b94");

void f08362b94(char *self)
{
    if ((*(S0835e710 **)(self + 8))->m_14c) {
        int a = y0809d514(x084ec240(*(char **)(self + 16)) + 0x1f4);
        a0836110c(x084ec27c(*(char **)(self + 16)), a);
        z08c6d43a(x084ec27c(*(char **)(self + 16)));
    } else {
        a0836105c(x084ec254(*(char **)(self + 16)), 0);
        z08c6d43a(x084ec254(*(char **)(self + 16)));
    }
}

struct W8 {
    int m_a;
    int m_b;
};
void wctor(W8 *w) __asm__("FUN_08445f9c");
void wdtor(W8 *w) __asm__("FUN_08445fcc");
void h08445fb0(char *o, const void *p) __asm__("FUN_08445fb0");
void f08362ce8(char *self, int *p) __asm__("FUN_08362ce8");

static inline char *sub7f4(char *self)
{
    return *(char **)(self + 8) + 0x7f4;
}

void f08362ce8(char *self, int *p)
{
    h08445fb0(sub7f4(self) + 0x94, p);
    a083610b4(x084ec268(*(char **)(self + 16)), (unsigned short)p[1]);
    z08c6d43a(x084ec268(*(char **)(self + 16)));
    W8 w;
    wctor(&w);
    w.m_a = 0;
    w.m_b = 0;
    h08445fb0(sub7f4(self) + 0x9c, &w);
    wdtor(&w);
}

struct S0835fd04 {
    char m_pad[0x9fc];
    unsigned m_9fc;
};
char *x084ec22c(char *a) __asm__("FUN_084ec22c");
int a0835e8bc(char *a, int v) __asm__("FUN_0835e8bc");
int a0835e96c(char *a, int v) __asm__("FUN_0835e96c");
int a0835e914(char *a, int v) __asm__("FUN_0835e914");
void err0807eea8(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");
extern const char file0835fd04[] __asm__("s_09493694");
extern const char msg0835fd04[] __asm__("s_0949375c");
void f0835fd04(char *self) __asm__("FUN_0835fd04");

void f0835fd04(char *self)
{
    switch ((*(S0835fd04 **)(self + 4))->m_9fc) {
    case 0:
        a0835e8bc(x084ec22c(*(char **)(self + 12)), 1);
        break;
    case 1:
        a0835e8bc(x084ec22c(*(char **)(self + 12)), 2);
        a0835e96c(x084ec22c(*(char **)(self + 12)), 5);
        a0835e914(x084ec22c(*(char **)(self + 12)), 1);
        break;
    case 2:
        a0835e8bc(x084ec22c(*(char **)(self + 12)), 2);
        a0835e96c(x084ec22c(*(char **)(self + 12)), 3);
        a0835e914(x084ec22c(*(char **)(self + 12)), 1);
        break;
    case 3:
        a0835e8bc(x084ec22c(*(char **)(self + 12)), 2);
        a0835e96c(x084ec22c(*(char **)(self + 12)), 1);
        a0835e914(x084ec22c(*(char **)(self + 12)), 1);
        break;
    case 4:
        a0835e8bc(x084ec22c(*(char **)(self + 12)), 4);
        break;
    default:
        err0807eea8(640, file0835fd04, msg0835fd04);
        break;
    }
    z08c6d43a(x084ec22c(*(char **)(self + 12)));
}
