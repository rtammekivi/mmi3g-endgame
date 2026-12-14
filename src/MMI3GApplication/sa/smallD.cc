/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9X0905edf8D1Ev=0x0806b194 */

struct X0905edf8 {
    char m_0[16];
    ~X0905edf8();
};
X0905edf8 get0905edf8(void *self) __asm__("FUN_0809313c");
void *new0905edf8(unsigned) __asm__("FUN_0807e738");
void ctor0905edf8(void *, const X0905edf8 &, int) __asm__("FUN_0905fb7c");
void *f0905edf8(void *self, int kind) __asm__("FUN_0905edf8");
void *f0905edf8(void *self, int kind)
{
    X0905edf8 x = get0905edf8(self);
    void *m = new0905edf8(80);
    if (m)
        ctor0905edf8(m, x, kind);
    return m;
}

struct Seq {
    char m_0[16];
    int m_16;
};
void trace0905eea4(Seq *, unsigned, int, int) __asm__("FUN_08094130");
char *mk0905eea4(Seq *, int) __asm__("FUN_0905edf8");
void snd0905eea4(Seq *, char *) __asm__("FUN_08093164");
int f0905eea4(Seq *self, int a, int b, int c) __asm__("FUN_0905eea4");
int f0905eea4(Seq *self, int a, int b, int c)
{
    trace0905eea4(self, 0x80000001, ++self->m_16, a);
    char *m = mk0905eea4(self, 1);
    char *q = m + 56;
    *(int *)(q + 8) = b;
    *(int *)(q + 12) = c;
    *(int *)(m + 52) = self->m_16;
    snd0905eea4(self, m);
    return self->m_16;
}
int f0905ef04(Seq *self, int a, int b, int c) __asm__("FUN_0905ef04");
int f0905ef04(Seq *self, int a, int b, int c)
{
    trace0905eea4(self, 0x80000002, ++self->m_16, a);
    char *m = mk0905eea4(self, 2);
    char *q = m + 56;
    *(int *)(q + 16) = b;
    *(int *)(q + 20) = c;
    *(int *)(m + 52) = self->m_16;
    snd0905eea4(self, m);
    return self->m_16;
}
char *mk09125960(Seq *, int) __asm__("FUN_091258a8");
int f09125960(Seq *self, int a, int b, int c) __asm__("FUN_09125960");
int f09125960(Seq *self, int a, int b, int c)
{
    trace0905eea4(self, 0x80000002, ++self->m_16, a);
    char *m = mk09125960(self, 2);
    char *q = m + 0x174;
    *(int *)(q + 20) = b;
    *(int *)(q + 24) = c;
    *(int *)(m + 52) = self->m_16;
    snd0905eea4(self, m);
    return self->m_16;
}
int f09125a38(Seq *self, int a, int b, int c) __asm__("FUN_09125a38");
int f09125a38(Seq *self, int a, int b, int c)
{
    trace0905eea4(self, 0x80000004, ++self->m_16, a);
    char *m = mk09125960(self, 4);
    char *q = m + 0x174;
    *(int *)(q + 20) = b;
    *(int *)(q + 24) = c;
    *(int *)(m + 52) = self->m_16;
    snd0905eea4(self, m);
    return self->m_16;
}

void *new0905ff5c(unsigned) __asm__("FUN_0807e738");
void ctor0905ff5c(void *, char *, int, int) __asm__("FUN_0906119c");
void *f0905ff5c(void *self, int *p) __asm__("FUN_0905ff5c");
void *f0905ff5c(void *self, int *p)
{
    void *m = new0905ff5c(72);
    if (m)
        ctor0905ff5c(m, (char *)p + 8, 0x202, *p);
    return m;
}

struct CHBString {
    CHBString &operator=(const CHBString &o) __asm__("FUN_080641d0");
    bool operator==(const CHBString &o) const __asm__("FUN_0806d7e8");
    int m_0;
};
struct S09132ed8 {
    S09132ed8 &operator=(const S09132ed8 &o) __asm__("FUN_09132ed8");
    int m_0;
    CHBString m_4, m_8, m_12;
};
S09132ed8 &S09132ed8::operator=(const S09132ed8 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
    }
    return *this;
}
struct S09133090 {
    S09133090 &operator=(const S09133090 &o) __asm__("FUN_09133090");
    bool operator==(const S09133090 &o) const __asm__("FUN_091330f4");
    CHBString m_0;
    CHBString m_4;
    int m_8;
};
S09133090 &S09133090::operator=(const S09133090 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
    }
    return *this;
}
bool S09133090::operator==(const S09133090 &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_4 == o.m_4;
            if (r)
                r = m_8 == o.m_8;
        }
    }
    return r;
}
