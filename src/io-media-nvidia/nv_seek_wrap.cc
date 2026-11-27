/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct FrSink {
    virtual int m0();
    virtual int Release();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int m7();
    virtual int m8();
    virtual int Flush(int a);
};

struct FrBase {
    int x0;
};

struct FrWrap {
    int x0;
    FrBase base;
    char pad[20];
    FrSink *sink;
    int active;
};

int fr_base_close(FrBase *b) __asm__("FUN_0819bba0");
int fr_base_read(FrBase *b, int a, int c, int d, long long *pos) __asm__("FUN_0819cb20");
int fr_base_write(FrBase *b, long long off, int d, int e, int f, long long *pos) __asm__("FUN_0819cd00");
int fr_base_write2(FrBase *b, int a, long long off, int e, int f, int g, long long *pos) __asm__("FUN_0819cd40");

int fr_wrap_close(FrWrap *p) __asm__("FUN_08198e80");
int fr_wrap_close(FrWrap *p)
{
    if (p->active) {
        p->sink->Release();
        p->active = 0;
    }
    return fr_base_close(&p->base);
}

int fr_base_attach(FrBase *b, int a, int c, int d) __asm__("FUN_0819bbe0");
int fr_base_open(FrBase *b, int a, int c, int d) __asm__("FUN_0819bc60");
int fr_base_ctl(FrBase *b, int a, int c, int d) __asm__("FUN_0819bca0");
int fr_base_pos(FrBase *b, int a, int c, int d) __asm__("FUN_0819be40");
int fr_base_run(FrBase *b, int a, int c, int d) __asm__("FUN_0819be60");

int fr_wrap_attach(FrWrap *p, int a, int c, int d)
{
    return fr_base_attach(&p->base, a, c, d);
}

int fr_wrap_open(FrWrap *p, int a, int c, int d)
{
    return fr_base_open(&p->base, a, c, d);
}

int fr_wrap_ctl(FrWrap *p, int a, int c, int d)
{
    return fr_base_ctl(&p->base, a, c, d);
}

int fr_wrap_pos(FrWrap *p, int a, int c, int d)
{
    return fr_base_pos(&p->base, a, c, d);
}

int fr_wrap_run(FrWrap *p, int a, int c, int d)
{
    return fr_base_run(&p->base, a, c, d);
}

int fr_wrap_read(FrWrap *p, int a, int c, int d, long long *pos) __asm__("FUN_08198f60");
int fr_wrap_read(FrWrap *p, int a, int c, int d, long long *pos)
{
    int r = fr_base_read(&p->base, a, c, d, pos);
    if ((unsigned)r >> 31)
        return r;
    if (p->active && *pos == 0x800) {
        r = p->sink->Flush(d);
        if ((unsigned)r >> 31)
            return r;
    }
    return 0;
}

int fr_wrap_write(FrWrap *p, long long off, int d, int e, int f, long long *pos) __asm__("FUN_08198fe0");
int fr_wrap_write(FrWrap *p, long long off, int d, int e, int f, long long *pos)
{
    int r = fr_base_write(&p->base, off, d, e, f, pos);
    if ((unsigned)r >> 31)
        return r;
    if (p->active && *pos == 0x800 && (off & 0x7ff) == 0) {
        r = p->sink->Flush(d);
        if ((unsigned)r >> 31)
            return r;
    }
    return 0;
}

int fr_wrap_write2(FrWrap *p, int a, long long off, int e, int f, int g, long long *pos) __asm__("FUN_08199080");
int fr_wrap_write2(FrWrap *p, int a, long long off, int e, int f, int g, long long *pos)
{
    int r = fr_base_write2(&p->base, a, off, e, f, g, pos);
    if ((unsigned)r >> 31)
        return r;
    if (p->active && *pos == 0x800 && (off & 0x7ff) == 0) {
        r = p->sink->Flush(g);
        if ((unsigned)r >> 31)
            return r;
    }
    return 0;
}
