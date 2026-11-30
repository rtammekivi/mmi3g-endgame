/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gl_Pos {
    short x;
    short y;
    unsigned char z;
};

struct gl_Ctl {
    virtual void v0();
    virtual void v1();
    virtual int attach(int a, unsigned char c, void *cmd, void *st);
    virtual int detach();
    virtual void v4();
    virtual void v5();
    virtual int v6();
    virtual void v7();
    virtual int v8(int a, int b, int c, int d);
    virtual int v9(int a, int b, int c);
    virtual int v10(int a, void *b, int c, int d);
    virtual void v11();
    virtual int v12(const unsigned char *a, int b);
    virtual int v13(const unsigned char *a, int b);
    virtual int v14(const unsigned short *a, int b);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual int v20(int a, int b, int type, int c);
};

struct gl_Sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gl_Ctl *ctl();
};

struct gl_Src {
    virtual void d1();
    virtual void d0();
    virtual gl_Sink *get();
    int v;
};

struct gl_Base3 {
    virtual void d1();
};

struct gl_Base {
    virtual void d1();
};

struct gl_St2 {
    char pad[56];
    int flag;
    void set(bool v) { flag = v ? 1 : 0; }
};

struct gl_Dev : gl_Base, gl_Src, gl_Base3 {
    char pad16[0x32c];
    gl_St2 s2;
    int f378;
};

struct gl_Msg;
struct gl_Recv;
int gl_dispatch(gl_Recv *r, gl_Msg *m) __asm__("FUN_08206dc0");
bool gl_attr_bit4(const unsigned char *p) __asm__("FUN_0812cb00");
bool gl_attr_nz(const unsigned char *p) __asm__("FUN_0812cb20");
int gl_attr_m12(const unsigned short *p) __asm__("FUN_0812cbe0");

int gl_dev_v6(gl_Dev *d) __asm__("FUN_082075e0");
int gl_dev_v6(gl_Dev *d)
{
    return d->get()->ctl()->v6();
}

int gl_dev_set1(gl_Dev *d, int a, int b, int c) __asm__("FUN_08207620");
int gl_dev_set1(gl_Dev *d, int a, int b, int c)
{
    return d->get()->ctl()->v20(a, b, 1, c);
}

int gl_dev_set2(gl_Dev *d, int a, int b) __asm__("FUN_08207680");
int gl_dev_set2(gl_Dev *d, int a, int b)
{
    return d->get()->ctl()->v20(a, b, 2, 0);
}

int gl_dev_set3(gl_Dev *d, int a, int b) __asm__("FUN_082076e0");
int gl_dev_set3(gl_Dev *d, int a, int b)
{
    return d->get()->ctl()->v20(a, b, 3, 0);
}

int gl_dev_set4(gl_Dev *d, int a, int b) __asm__("FUN_08207740");
int gl_dev_set4(gl_Dev *d, int a, int b)
{
    return d->get()->ctl()->v20(a, b, 4, 0);
}

int gl_dev_set5(gl_Dev *d, int a, int b) __asm__("FUN_082077a0");
int gl_dev_set5(gl_Dev *d, int a, int b)
{
    return d->get()->ctl()->v20(a, b, 5, 0);
}

int gl_dev_set6(gl_Dev *d, int a, int b) __asm__("FUN_08207800");
int gl_dev_set6(gl_Dev *d, int a, int b)
{
    return d->get()->ctl()->v20(a, b, 6, 0);
}

int gl_dev_dispatch(gl_Recv *r, gl_Msg *m) __asm__("FUN_08207860");
int gl_dev_dispatch(gl_Recv *r, gl_Msg *m)
{
    return gl_dispatch(r, m);
}

int gl_dev_v8(gl_Dev *d, int a, int b, int c, int e) __asm__("FUN_08207880");
int gl_dev_v8(gl_Dev *d, int a, int b, int c, int e)
{
    return d->get()->ctl()->v8(a, b, c, e);
}

int gl_dev_v9(gl_Dev *d, int a, int b, int c) __asm__("FUN_082078e0");
int gl_dev_v9(gl_Dev *d, int a, int b, int c)
{
    d->s2.flag = c;
    return d->get()->ctl()->v9(a, b, c);
}

int gl_dev_v10(gl_Dev *d, int a, int b, int c, int e) __asm__("FUN_08207940");
int gl_dev_v10(gl_Dev *d, int a, int b, int c, int e)
{
    d->f378 = c;
    return d->get()->ctl()->v10(a, (void *)b, c, e);
}

int gl_dev_v12(gl_Dev *d, const unsigned char *a, int b) __asm__("FUN_082079a0");
int gl_dev_v12(gl_Dev *d, const unsigned char *a, int b)
{
    d->s2.set(gl_attr_bit4(a));
    return d->get()->ctl()->v12(a, b);
}

int gl_dev_v13(gl_Dev *d, const unsigned char *a, int b) __asm__("FUN_08207a00");
int gl_dev_v13(gl_Dev *d, const unsigned char *a, int b)
{
    d->s2.set(gl_attr_nz(a));
    return d->get()->ctl()->v13(a, b);
}

int gl_dev_v14(gl_Dev *d, const unsigned short *a, int b) __asm__("FUN_08207a60");
