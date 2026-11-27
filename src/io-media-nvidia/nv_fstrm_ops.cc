/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gp_stream {
    virtual void v0();
    virtual int Release();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Seek(long long pos, int whence);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int Read(unsigned long long size, void *buf, unsigned long long *got);
};

void gp_free(void *p) __asm__("FUN_0816ff20");

struct gp_fstrm {
    void *x0;
    int x4;
    int x8;
    void *x12;
    char pad16[0x238 - 16];
    gp_stream *strm;
};

static inline bool gp_ok(int r)
{
    return r >= 0;
}

int gp_fstrm_seek(gp_fstrm *s, int pos) __asm__("FUN_08217b00");
int gp_fstrm_seek(gp_fstrm *s, int pos)
{
    int r = -4;
    if (s->strm)
        r = gp_ok(s->strm->Seek(pos, 0)) ? 0 : -4;
    return r;
}

unsigned long long gp_fstrm_read(gp_fstrm *s, void *buf, unsigned long long size, unsigned long long n) __asm__("FUN_08217b60");
unsigned long long gp_fstrm_read(gp_fstrm *s, void *buf, unsigned long long size, unsigned long long n)
{
    unsigned long long r = 0;
    if (s->strm) {
        unsigned long long got;
        if (gp_ok(s->strm->Read(size * n, buf, &got)))
            r = got;
    }
    return r;
}

int gp_fstrm_close(gp_fstrm *s) __asm__("FUN_08217be0");
int gp_fstrm_close(gp_fstrm *s)
{
    if (s->strm) {
        s->strm->Release();
        s->strm = 0;
    }
    if (s->x12) {
        gp_free(s->x12);
        s->x12 = 0;
    }
    if (s->x0) {
        gp_free(s->x0);
        s->x0 = 0;
    }
    return 0;
}
