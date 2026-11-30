/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3=0x08045630 __divdi3_i4=0x08045630 _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 memcpy=0x0804524c */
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

int nv_obj_seek(void *o, long long off) __asm__("FUN_0812e940");
int nv_obj_get_header(void *o, NvEsBuf **b) __asm__("FUN_08130960");
int nv_obj_get_data(void *o, NvEsBuf **b) __asm__("FUN_08130e40");
int nv_buf_lock(NvEsBuf *b, unsigned *size) __asm__("FUN_081348a0");
void nv_buf_release(NvEsBuf *b) __asm__("FUN_081348e0");
void *nv_realloc(void *p, unsigned n) __asm__("FUN_0816ff00");

struct NvEsLock {
    NvEsBuf *b;
    unsigned size;
};

int nv_es_seek(NvEsDemux *const d, long long t, long long *out) __asm__("FUN_08121da0");
int nv_es_seek(NvEsDemux *const d, long long t, long long *out)
{
    if (out)
        *out = -1LL;
    int i;
    for (i = 0; i < 2; i++) {
        if (d->type[i] == 5)
            continue;
        {
            int r = nv_obj_seek(d->obj[i], t * d->rate[i] / 1000000);
            if (r != 0)
                return 0x8000000a;
            d->pos[i] = t;
            d->x48[i] = r;
        }
    }
    d->seeked = 1;
    if (out)
        *out = t;
    return 0;
}
