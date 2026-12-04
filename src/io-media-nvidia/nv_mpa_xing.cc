/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 memcmp=0x08045828 */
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
};
__asm__(".set _ZN8nv_parseC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZTV8nv_parse, 0x082b836c - 8");

extern const char xing_tag[] __asm__("s_082af228");
extern const char info_tag[] __asm__("s_082af230");

struct nv_xing {
    char tag[4];
    unsigned flags;
    unsigned frames;
    unsigned bytes;
    unsigned char toc[100];
    unsigned quality;
};

struct nv_mpa_frame {
    int x0;
    int x4;
    int layer;
    char pad[28 - 12];
    unsigned size;
    unsigned off;
};

int nv_mpa_xing(nv_xing *x, nv_mpa_frame *f, unsigned char *buf) __asm__("FUN_080f1bc0");

int nv_mpa_xing(nv_xing *x, nv_mpa_frame *f, unsigned char *buf)
{
    if (f->layer != 3)
        return 0;
    try {
        nv_parse p(0, buf, f->off + 4, f->size);
        p.read(x->tag, 4);
        if (memcmp(x->tag, xing_tag, 4) != 0 && memcmp(x->tag, info_tag, 4) != 0)
            return 0;
        x->flags = p.read32();
        if (x->flags & 1)
            x->frames = p.read32();
        if (x->flags & 2)
            x->bytes = p.read32();
        if (x->flags & 4)
            p.read(x->toc, 100);
        if (x->flags & 8)
            x->quality = p.read32();
    } catch (int) {
        return 0;
    }
    return 1;
}
