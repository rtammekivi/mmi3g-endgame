/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gp_stream {
    virtual void v0();
    virtual int Release();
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

static inline int gp_fstrm_close(gp_fstrm *s)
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

int gp_fstrm_release(gp_fstrm *s) __asm__("FUN_08217660");
int gp_fstrm_release(gp_fstrm *s)
{
    int r = 0;
    if (s->x0)
        r = gp_fstrm_close(s);
    gp_free(s);
    return r;
}
