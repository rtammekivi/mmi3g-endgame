/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileBrowser[] __asm__("s_094ec4c0");

struct BrowserProxy {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(int a);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(int a);
    virtual void v10();
    virtual void v11();
};

void fwd083abbdc(BrowserProxy **p) __asm__("FUN_083abbdc");
void fwd083abc84(BrowserProxy **p) __asm__("FUN_083abc84");
void fwd083abcb8(BrowserProxy **p) __asm__("FUN_083abcb8");
void fwd083abc10(void *self, BrowserProxy **p, int a) __asm__("FUN_083abc10");
void fwd083abd44(void *self, BrowserProxy **p, int a) __asm__("FUN_083abd44");

void fwd083abbdc(BrowserProxy **p)
{
    if (p == 0)
        hbAssertFailed(40, fileBrowser);
    else
        (*p)->v6();
}

void fwd083abc84(BrowserProxy **p)
{
    if (p == 0)
        hbAssertFailed(71, fileBrowser);
    else
        (*p)->v11();
}

void fwd083abcb8(BrowserProxy **p)
{
    if (p == 0)
        hbAssertFailed(81, fileBrowser);
    else
        (*p)->v7();
}

void fwd083abc10(void *self, BrowserProxy **p, int a)
{
    if (p == 0)
        hbAssertFailed(49, fileBrowser);
    else
        (*p)->v9(a);
}

void fwd083abd44(void *self, BrowserProxy **p, int a)
{
    if (p == 0)
        hbAssertFailed(112, fileBrowser);
    else
        (*p)->v3(a);
}

void base083a6ab4(void *p) __asm__("FUN_083a6ab4");
extern char vt083a6fd0[] __asm__("d_094eb448");
extern char vt083a7180[] __asm__("d_094eb468");
extern char vt083a76f8[] __asm__("d_094eb53c");
void ctor083a6fd0(char *self, int a, int b, int c, int d) __asm__("FUN_083a6fd0");
void ctor083a7180(char *self, int a, int b, int c, int d) __asm__("FUN_083a7180");
void ctor083a76f8(char *self, int a, int b, int c, int d) __asm__("FUN_083a76f8");

void ctor083a6fd0(char *self, int a, int b, int c, int d)
{
    base083a6ab4(self);
    *(char **)self = vt083a6fd0;
    *(int *)(self + 12) = b;
    *(int *)(self + 16) = c;
    *(int *)(self + 20) = d;
}

void ctor083a7180(char *self, int a, int b, int c, int d)
{
    base083a6ab4(self);
    *(char **)self = vt083a7180;
    *(int *)(self + 12) = b;
    *(int *)(self + 16) = c;
    *(int *)(self + 20) = d;
}

void ctor083a76f8(char *self, int a, int b, int c, int d)
{
    base083a6ab4(self);
    *(char **)self = vt083a76f8;
    *(int *)(self + 12) = b;
    *(int *)(self + 16) = c;
    *(int *)(self + 20) = d;
}

struct S083aaa8c {
    char m_0[36];
    int m_36;
};

int sub083aa7a4(S083aaa8c *self) __asm__("FUN_083aa7a4");
int call083aaa8c(int o, int h, int a, int b, int c) __asm__("FUN_08f64318");
int call083aaad0(int o, int h, int a, int b, int c) __asm__("FUN_08f64398");
int call083aab14(int o, int h, int a, int b, int c) __asm__("FUN_08f64234");
int f083aaa8c(S083aaa8c *self, int a, int b, int c) __asm__("FUN_083aaa8c");
int f083aaad0(S083aaa8c *self, int a, int b, int c) __asm__("FUN_083aaad0");
int f083aab14(S083aaa8c *self, int a, int b, int c) __asm__("FUN_083aab14");

int f083aaa8c(S083aaa8c *self, int a, int b, int c)
{
    return call083aaa8c(self->m_36, sub083aa7a4(self), a, b, c);
}

int f083aaad0(S083aaa8c *self, int a, int b, int c)
{
    return call083aaad0(self->m_36, sub083aa7a4(self), a, b, c);
}

int f083aab14(S083aaa8c *self, int a, int b, int c)
{
    return call083aab14(self->m_36, sub083aa7a4(self), a, b, c);
}
