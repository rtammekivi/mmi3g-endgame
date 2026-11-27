/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strlen=0x08045d20 strcpy=0x08044fb8 _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 _ZdaPv=0x08045984 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned int n, const std::nothrow_t &) throw();
extern "C" unsigned strlen(const char *s);
extern "C" char *strcpy(char *d, const char *s);

struct NvEsPkt {
    int type;
    unsigned char *data;
    unsigned cap;
    unsigned len;
};

struct NvEsDmx {
    char info[88];
    char *name;
    int arg;
    void *obj60;
    void *obj64;
    char single;
    int x6c;
    int need_hdr;
    int need_audio;
    int seeked;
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
    int xc8[2];
    long long pos[2];
    long long xe0[2];
    int Next(int *which) __asm__("FUN_081210a0");
};

int nv_obj_close(void *o) __asm__("FUN_0812db80");
int nv_obj60_close(void *o) __asm__("FUN_0812f480");
void nv_heap_free(void *p) __asm__("FUN_0816ff20");
int nv_es_probe(NvEsDmx *d) __asm__("FUN_081212c0");
int nv_es_open(NvEsDmx *d, const char *name, int arg) __asm__("FUN_08120f20");
int nv_es_close(NvEsDmx *d) __asm__("FUN_08120fc0");

int nv_es_reopen(NvEsDmx *d) __asm__("FUN_08120ea0");
int nv_es_reopen(NvEsDmx *d)
{
    char *s = new (std::nothrow) char[strlen(d->name) + 1];
    if (!s)
        return 0x80000010;
    strcpy(s, d->name);
    int r = nv_es_open(d, s, d->arg);
    delete[] s;
    return r;
}

int nv_es_open(NvEsDmx *d, const char *name, int arg)
{
    if (__builtin_expect(!name || !arg, 0))
        return 0x8000000e;
    nv_es_close(d);
    d->arg = arg;
    d->name = new (std::nothrow) char[strlen(name) + 1];
    if (__builtin_expect(!d->name, 0))
        return 0x80000010;
    strcpy(d->name, name);
    int r = nv_es_probe(d);
    if (r < 0)
        return r;
    return 0;
}

int nv_es_close(NvEsDmx *d)
{
    if (d->type[0] != 5) {
        nv_obj_close(d->obj[0]);
        d->type[0] = 5;
    }
    if (d->type[1] != 5) {
        nv_obj_close(d->obj[1]);
        d->type[1] = 5;
    }
    if (d->obj60) {
        nv_obj60_close(d->obj60);
        d->obj60 = 0;
    }
    if (d->obj64) {
        nv_heap_free(d->obj64);
        d->obj64 = 0;
    }
    if (d->name) {
        delete[] d->name;
        d->name = 0;
    }
    if (d->hdr)
        delete[] d->hdr;
    d->hdr = 0;
    d->hdr_len = 0;
    return 0;
}

int NvEsDmx::Next(int *which)
{
    if (eos[0] && __builtin_expect(eos[1] != 0, 0)) {
        *which = 2;
        return 0x8000000a;
    }
    if (single == 1) {
        *which = type[0] == 5;
        return 0;
    }
    if (mode == 1 || mode == 2) {
        if (!eos[0]) {
            *which = 0;
            return 0;
        }
        eos[1] = 1;
        return 0x8000000a;
    }
    if (!eos[0] && (pos[0] < pos[1] || eos[1])) {
        *which = 0;
        return 0;
    }
    *which = 1;
    return 0;
}
