/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 memcmp=0x08045828 _Znaj=0x08044fdc _ZdaPv=0x08045984 */
__asm__(".set _ZTIi, d_082a9f28");
extern "C" {
namespace std {
int memcmp(const void *a, const void *b, unsigned n);
}
}
using std::memcmp;

struct nv_parse {
    virtual ~nv_parse() {}
    virtual void key();
    char d[28];
    nv_parse(int o, unsigned char *buf, unsigned start, unsigned size) throw(int);
    void read(void *dst, int n) throw(int) __asm__("FUN_08181100");
    unsigned read32() throw(int) __asm__("FUN_08181440");
    unsigned short read16() throw(int) __asm__("FUN_08181520");
    unsigned bits(unsigned n) throw(int) __asm__("FUN_081817c0");
};
__asm__(".set _ZN8nv_parseC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZTV8nv_parse, 0x082b836c - 8");

extern const char vbri_tag[] __asm__("s_082af220");

struct nv_toc {
    unsigned *p;
    void reset(unsigned *q)
    {
        if (q != p) {
            delete[] p;
            p = q;
        }
    }
};

struct nv_vbri {
    char tag[4];
    unsigned short version;
    unsigned short delay;
    unsigned short quality;
    unsigned bytes;
    unsigned frames;
    unsigned short toc_count;
    unsigned short scale;
    unsigned short entry_size;
    unsigned short frames_per;
    nv_toc toc;
};

struct nv_mpa_frame {
    int x0;
    int x4;
    int layer;
    char pad[28 - 12];
    unsigned size;
    unsigned off;
};

int nv_mpa_vbri(nv_vbri *v, nv_mpa_frame *f, unsigned char *buf) __asm__("FUN_080f15e0");

int nv_mpa_vbri(nv_vbri *v, nv_mpa_frame *f, unsigned char *buf)
{
    if (f->layer != 3)
        return 0;
    try {
        nv_parse p(0, buf, 36, f->size);
        p.read(v->tag, 4);
        if (memcmp(v->tag, vbri_tag, 4) != 0)
            return 0;
        v->version = p.read16();
        v->delay = p.read16();
        v->quality = p.read16();
        v->bytes = p.read32();
        v->frames = p.read32();
        v->toc_count = p.read16();
        v->scale = p.read16();
        v->entry_size = p.read16();
        v->frames_per = p.read16();
        v->toc.reset(new unsigned[v->toc_count]);
        if (!v->toc.p)
            return 0;
        for (unsigned i = 0; i < v->toc_count; i++)
            v->toc.p[i] = p.bits(v->entry_size * 8);
    } catch (int) {
        return 0;
    }
    return 1;
}
