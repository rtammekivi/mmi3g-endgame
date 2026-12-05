/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hd_cmdbuf {
    int idx, cnt;
    void *base;
    int id, wr;
    void *f20;
    int f24, len;
    int pad[10];
};

struct hd_out {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int alloc(void *d);
    virtual void v4();
    virtual int release(int id);
    virtual void v6();
    virtual int unlock(int h);
    virtual int submit(hd_cmdbuf *b);
};

struct hd_ring {
    void *base;
    int id, wr, avail, cnt;
    void *f20;
    int f24, pos, size;
};

struct CNvH264PredVP1 {
    void *vptr;
    unsigned m4, m8;
    hd_ring ring[4];
    short *m156;
    unsigned char *m160;
    void *m164;
    void *m168;
    hd_out *m172;

    int flush() __asm__("FUN_082514a0");
    int flush2() __asm__("FUN_08251540");
};

int CNvH264PredVP1::flush()
{
    hd_cmdbuf b;
    for (int i = 0; i <= 3; i++) {
        hd_ring *r = &ring[i];
        if (r->avail && r->cnt) {
            b.base = r->base;
            b.f20 = r->f20;
            b.cnt = r->cnt;
            b.idx = i;
            b.id = r->id;
            b.wr = r->wr;
            b.f24 = r->f24;
            b.len = r->pos * 2;
            m172->submit(&b);
            m172->release(r->id);
            m172->unlock(r->f24);
            r->avail = 0;
        }
    }
    return 0;
}

int CNvH264PredVP1::flush2()
{
    for (int i = 0; i <= 1; i++) {
        hd_ring *r = &ring[i];
        if (r->avail && r->cnt) {
            hd_cmdbuf b;
            b.base = r->base;
            b.f20 = r->f20;
            b.cnt = r->cnt;
            b.idx = i;
            b.id = r->id;
            b.wr = r->wr;
            b.f24 = r->f24;
            b.len = r->pos * 2;
            m172->submit(&b);
            m172->release(r->id);
            m172->unlock(r->f24);
            r->avail = 0;
        }
    }
    return 0;
}
