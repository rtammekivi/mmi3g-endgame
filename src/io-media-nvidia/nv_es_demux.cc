/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 memcpy=0x0804524c */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned int n, const std::nothrow_t &) throw();
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct NvEsBuf {
    unsigned char *data;
    unsigned size;
};

struct NvEsOut {
    int valid;
    unsigned char *data;
    unsigned cap;
    unsigned len;
};

struct NvEsDemux {
    char pad0[0x78];
    int seeked;
    int pad7c[2];
    int mode;
    unsigned char *hdr;
    unsigned hdr_len;
    void *obj[2];
    int pad98[4];
    int type[2];
    int padb0[4];
    int x48[2];
    unsigned rate[2];
    long long pos[2];
};

int nv_obj_get_header(void *o, NvEsBuf **b) __asm__("FUN_08130960");
int nv_obj_get_data(void *o, NvEsBuf **b) __asm__("FUN_08130e40");
int nv_buf_lock(NvEsBuf *b, unsigned long *size) __asm__("FUN_081348a0");
int nv_buf_release(NvEsBuf *b) __asm__("FUN_081348e0");
void *nv_realloc(void *p, unsigned n) __asm__("FUN_0816ff00");

struct NvEsLock {
    NvEsBuf *b;
    unsigned long size;
};

int nv_es_mode(NvEsDemux *d, int mode) __asm__("FUN_08121e80");
int nv_es_mode(NvEsDemux *d, int mode)
{
    d->mode = mode;
    return 0;
}

int nv_es_read_header(NvEsDemux *d) __asm__("FUN_08121ea0");
int nv_es_read_header(NvEsDemux *d)
{
    NvEsLock l;
    if (nv_obj_get_header(d->obj[0], &l.b) != 0)
        return 1;
    if (__builtin_expect(nv_buf_lock(l.b, &l.size) != 0, 0)) {
        nv_buf_release(l.b);
        return 0x8000000a;
    }
    d->hdr_len = l.size;
    d->hdr = new (std::nothrow) unsigned char[l.size];
    if (__builtin_expect(!d->hdr, 0)) {
        nv_buf_release(l.b);
        return 0x80000010;
    }
    memcpy(d->hdr, l.b->data, d->hdr_len);
    nv_buf_release(l.b);
    return 0;
}

int nv_es_read_audio(NvEsDemux *d, NvEsOut *o) __asm__("FUN_08121f80");
int nv_es_read_audio(NvEsDemux *d, NvEsOut *o)
{
    NvEsLock l;
    if (d->type[1] == 3)
        return 1;
    if (nv_obj_get_data(d->obj[1], &l.b) != 0)
        return 1;
    if (__builtin_expect(nv_buf_lock(l.b, &l.size) != 0, 0)) {
        nv_buf_release(l.b);
        return 0x8000000a;
    }
    unsigned long n = l.size;
    o->valid = 1;
    if (n > o->cap) {
        o->data = (unsigned char *)nv_realloc(o->data, n);
        if (__builtin_expect(!o->data, 0)) {
            nv_buf_release(l.b);
            return 0x80000010;
        }
        n = l.size;
        o->cap = n;
    }
    o->len = n;
    memcpy(o->data, l.b->data, n);
    nv_buf_release(l.b);
    return 0;
}
