/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fixdfdi=0x08045b10 memcpy=0x0804524c memmove=0x080450d8 _ZdaPv=0x08045984 */
extern "C" void *memcpy(void *d, const void *s, unsigned n);
extern "C" void *memmove(void *d, const void *s, unsigned n);

struct NvEsBuf {
    unsigned char *data;
    unsigned size;
};

struct NvEsPkt {
    int type;
    unsigned char *data;
    unsigned cap;
    unsigned len;
    long long pts;
    long long dur;
    long long seq;
};

struct NvEsSink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void Eos();
};

struct NvEsDmx {
    char info[88];
    char *name;
    NvEsSink *sink;
    void *obj60;
    NvEsBuf *buf;
    char single;
    int x6c;
    int need_hdr;
    int need_audio;
    long seeked;
    int x7c;
    int x80;
    int mode;
    unsigned char *hdr;
    unsigned hdr_len;
    void *obj[2];
    int x98[2];
    float rate[2];
    int type[2];
    long long xb0[2];
    int eos[2];
    unsigned scale[2];
    long long pos[2];
    long long seq[2];
};

int mp4_set_handle_data(NvEsBuf *h, unsigned size, unsigned char *data) __asm__("FUN_08134860");
int mp4_rd_dac0(void *a, void *b, void *c, void *d, void *e, void *f) __asm__("FUN_0812e980");
int mp4_rd_db00(void *a, void *b, void *c, void *d, void *e, void *f) __asm__("FUN_0812e9c0");
int nv_buf_lock(NvEsBuf *b, unsigned *size) __asm__("FUN_081348a0");
void *nv_realloc(void *p, unsigned n) __asm__("FUN_0816ff00");

int nv_es_read_video(NvEsDmx *d, NvEsPkt *p) __asm__("FUN_081219a0");
int nv_es_read_video(NvEsDmx *d, NvEsPkt *p)
{
    unsigned cts;
    unsigned dts;
    int flags = 0;
    int r;

    mp4_set_handle_data(d->buf, p->cap, p->data);
    if (p->type == 0) {
        if (d->seeked || d->mode == 1 || d->mode == 2)
            flags |= 1;
        d->seeked = 0;
    }
    if (d->mode != 2)
        r = mp4_rd_dac0(d->obj[p->type], d->buf, &p->len, &flags, &cts, &dts);
    else
        r = mp4_rd_db00(d->obj[p->type], d->buf, &p->len, &flags, &cts, &dts);
    if (p->len > p->cap) {
        p->data = d->buf->data;
        r = nv_buf_lock(d->buf, &p->cap);
    }
    p->seq = d->seq[p->type]++;
    if (r != 0) {
        if (d->mode == 1 || d->mode == 2) {
            d->eos[0] = 1;
            d->eos[1] = 1;
        } else {
            p->dur = 0;
            p->pts = d->pos[p->type];
            d->eos[p->type] = 1;
        }
        if ((d->eos[0] && (d->eos[1] || d->type[1] == 5)) || (d->eos[1] && d->type[0] == 5))
            d->sink->Eos();
    } else {
        p->dur = (long long)((double)dts / (double)d->scale[p->type]);
        p->pts = (long long)((double)dts / (double)d->scale[p->type] * 1000000.0);
        d->pos[p->type] = p->pts;
        if (p->type == 0) {
            if (d->hdr) {
                if (p->len + d->hdr_len > p->cap) {
                    p->data = (unsigned char *)nv_realloc(p->data, p->len + d->hdr_len);
                    if (!p->data)
                        return 0x80000010;
                    p->cap = p->len + d->hdr_len;
                }
                memmove(p->data + d->hdr_len, p->data, p->len);
                memcpy(p->data, d->hdr, d->hdr_len);
                p->len += d->hdr_len;
                delete[] d->hdr;
                d->hdr = 0;
                d->hdr_len = 0;
            }
            if (d->type[0] == 2 && p->len > 4) {
                unsigned char *q = p->data;
                unsigned char *end = q + p->len;
                do {
                    unsigned n = (q[0] << 24) | (q[1] << 16) | (q[2] << 8) | q[3];
                    q[0] = 0;
                    q[1] = 0;
                    q[2] = 0;
                    q[3] = 1;
                    n += 4;
                    q += n;
                } while (q < end);
            }
        }
    }
    return 0;
}
