/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
    unsigned long len;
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
    int Read(NvEsPkt *p) __asm__("FUN_081211a0");
};

int nv_es_read_header(NvEsDmx *d, NvEsPkt *p) __asm__("FUN_08121ea0");
int nv_es_read_audio(NvEsDmx *d, NvEsPkt *p) __asm__("FUN_08121f80");
int nv_es_read_video(NvEsDmx *d, NvEsPkt *p) __asm__("FUN_081219a0");

int NvEsDmx::Read(NvEsPkt *p)
{
    if (!p)
        return 0x8000000e;
    p->len = 0;
    if (__builtin_expect(need_hdr != 0, 1)) {
        need_hdr = 0;
        if (type[0] != 5) {
            int r = nv_es_read_header(this, p);
            if (r < 0)
                return r;
            if (p->len)
                return 0;
        }
    }
    if (__builtin_expect(need_audio != 0, 1)) {
        need_audio = 0;
        if (type[1] != 5) {
            int r = nv_es_read_audio(this, p);
            if (r < 0)
                return r;
            if (p->len)
                return 0;
        }
    }
    if (p->type != 2)
        return nv_es_read_video(this, p);
    return 0x8000000f;
}
