/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -fno-exceptions -fno-rtti */
extern "C" {
void *memcpy(void *d, const void *s, unsigned n);
void *malloc(unsigned n);
void iom_dbg_line(const char *line, int len);
}

#include "nv_file_video.h"

#define NV_NO_SIZE ((int)0x80000018)

struct NvVideoCb {
    virtual void d1();
    virtual void d0();
    virtual int Need();
    virtual int Error(int err);
    virtual int Eos();
};

struct NvVideoData {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int Eos();
    virtual void v19();
    virtual void v20();
    virtual int Push(void *buf);
};

struct NvVideoDev {
    virtual void v0();
    virtual int Release();
    virtual void v2();
    virtual void v3();
    virtual int Open(void *cb, void *clock, int c);
    virtual int Close();
    virtual int Flush();
    virtual void v7();
    virtual int Configure(NvVReq *r);
    virtual void v9();
    virtual int Bind(void *mode);
};

struct NvVideoBuf {
    virtual int AddRef();
    virtual int Release();
    unsigned char *data;
    unsigned size;
    unsigned char *pos;
    unsigned len;
};

int nv_dev_create(int type, NvVideoDev **dev) __asm__("FUN_0810e140");
int nv_holder_flush(NvHolder *h) __asm__("FUN_080de8c0");
int nv_holder_type(NvHolder *h, int type) __asm__("FUN_080dec20");

#define DVD_PLAYERS 8
#define STILL_SIZE 0x40000

static NvHolder *dvds[DVD_PLAYERS];
static NvHolder *dvd;
static NvVReq dvd_req;
static int dvd_away;
static int dvd_ending;
static int dvd_still;
static unsigned char *still;
static unsigned still_len;

static NvVideoData *data_of(NvHolder *h)
{
    return (NvVideoData *)((char *)h->obj + 8);
}

static NvHolder **slot_of(NvHolder *h)
{
    for (int i = 0; i < DVD_PLAYERS; i++)
        if (dvds[i] == h)
            return &dvds[i];
    return 0;
}

static int set_type(NvHolder *h, int type)
{
    NvVideoDev *d = (NvVideoDev *)h->obj;
    int r;
    if (d) {
        if (type == h->type)
            return 0;
        r = d->Close();
        if (r)
            return r;
        d->Release();
        h->obj = 0;
    }
    r = nv_dev_create(type, &d);
    if (r)
        return r;
    h->type = type;
    r = d->Open(h->cb, h->clock, h->c);
    if (r) {
        d->Release();
        return r;
    }
    d->Bind(h->mode);
    h->obj = d;
    return 0;
}

static int configure(NvHolder *h, NvVReq *r)
{
    int err = set_type(h, r->fourcc);
    return err < 0 ? err : ((NvVideoDev *)h->obj)->Configure(r);
}

static int close_dev(NvHolder *h)
{
    NvVideoDev *d = (NvVideoDev *)h->obj;
    if (!d)
        return 0;
    int r = d->Close();
    if (r)
        return r;
    d->Release();
    h->obj = 0;
    return 0;
}

static int find_sequence(const NvVideoBuf *b)
{
    for (unsigned i = 0; i + 4 <= b->len; i++) {
        const unsigned char *p = b->pos + i;
        if (!p[0] && !p[1] && p[2] == 1 && p[3] == 0xb3)
            return i;
    }
    return -1;
}

static void keep(const NvVideoBuf *b, int sequence)
{
    const unsigned char *p = b->pos;
    unsigned n = b->len;
    dvd_still = 0;
    if (sequence >= 0) {
        p += sequence;
        n -= sequence;
        still_len = 0;
    } else if (!still_len) {
        return;
    }
    if (!still)
        still = (unsigned char *)malloc(STILL_SIZE);
    if (!still || still_len + n > STILL_SIZE) {
        still_len = 0;
        return;
    }
    memcpy(still + still_len, p, n);
    still_len += n;
}

static void forget(void)
{
    still_len = 0;
    dvd_still = 0;
}

static int come_back(NvHolder *h)
{
    int r = configure(h, &dvd_req);
    iom_dbg_line(r < 0 ? "dvd video failed\n" : "dvd video is back\n", r < 0 ? 17 : 18);
    dvd_away = r < 0;
    return !dvd_away;
}

int nv_dvd_open(void)
{
    return dvd != 0;
}

void nv_dvd_give_way(void)
{
    nv_film_leaving = 1;
    for (int i = 0; i < DVD_PLAYERS; i++) {
        NvHolder *h = dvds[i];
        if (!h || !h->obj)
            continue;
        iom_dbg_line("dvd video gives way\n", 20);
        ((NvVideoDev *)h->obj)->Flush();
        close_dev(h);
    }
    nv_film_leaving = 0;
    if (!dvd || dvd_away)
        return;
    NvVideoCb *cb = (NvVideoCb *)dvd->cb;
    dvd_away = 1;
    cb->Need();
    if (dvd_ending)
        cb->Eos();
    dvd_ending = 0;
}

void nv_dvd_return(void)
{
    nv_decoder_lock();
    if (dvd && dvd_away && dvd_still && still_len && !nv_raw_video_open) {
        NvVideoBuf *b = (NvVideoBuf *)nv_untimed_buf(still, still_len);
        if (b && come_back(dvd) && data_of(dvd)->Push(b) >= 0)
            data_of(dvd)->Eos();
        if (b)
            b->Release();
    }
    nv_decoder_unlock();
}

int nv_holder_type(NvHolder *h, int type)
{
    nv_decoder_lock();
    NvHolder **slot = slot_of(h);
    if (!slot && (slot = slot_of(0)))
        *slot = h;
    int r = nv_raw_video_open ? 0 : set_type(h, type);
    nv_decoder_unlock();
    return r;
}

int nv_holder_configure(NvHolder *h, NvVReq *r)
{
    if (!r->width || !r->height)
        return NV_NO_SIZE;
    if (!slot_of(h))
        return configure(h, r);
    nv_decoder_lock();
    memcpy(&dvd_req, r, sizeof dvd_req);
    dvd = h;
    dvd_ending = 0;
    forget();
    dvd_away = nv_raw_video_open != 0;
    int err = dvd_away ? 0 : configure(h, r);
    nv_film_mark();
    nv_decoder_unlock();
    return err;
}

int nv_holder_push(NvHolder *h, void *buf)
{
    if (h != dvd)
        return h->obj ? data_of(h)->Push(buf) : 0;
    if (!nv_decoder_trylock())
        return 0;
    int sequence = find_sequence((NvVideoBuf *)buf);
    if (dvd_away && !nv_raw_video_open && sequence >= 0)
        come_back(h);
    dvd_ending = 0;
    int r = dvd_away || !h->obj ? 0 : data_of(h)->Push(buf);
    if (r >= 0)
        keep((NvVideoBuf *)buf, sequence);
    nv_decoder_unlock();
    return r;
}

int nv_holder_eos(NvHolder *h)
{
    if (h != dvd)
        return h->obj ? data_of(h)->Eos() : 0;
    nv_decoder_lock();
    int away = dvd_away;
    int r = away || !h->obj ? 0 : data_of(h)->Eos();
    dvd_ending = !away;
    dvd_still = 1;
    nv_decoder_unlock();
    if (away)
        ((NvVideoCb *)h->cb)->Eos();
    return r;
}

int nv_holder_flush(NvHolder *h)
{
    if (h != dvd)
        return h->obj ? ((NvVideoDev *)h->obj)->Flush() : 0;
    nv_decoder_lock();
    dvd_ending = 0;
    forget();
    int r = h->obj ? ((NvVideoDev *)h->obj)->Flush() : 0;
    nv_decoder_unlock();
    return r;
}

int nv_holder_close(NvHolder *h)
{
    NvHolder **slot = slot_of(h);
    if (!slot)
        return close_dev(h);
    nv_decoder_lock();
    int r = close_dev(h);
    if (!r) {
        *slot = 0;
        if (h == dvd) {
            dvd = 0;
            dvd_away = dvd_ending = 0;
            nv_film_mark();
        }
    }
    nv_decoder_unlock();
    return r;
}
