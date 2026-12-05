/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 memcpy=0x0804524c */
__asm__(".set _ZTIi, d_082a9f28");
extern "C" {
namespace std {
void *memcpy(void *d, const void *s, unsigned n);
}
}
using std::memcpy;

struct nv_parse {
    virtual ~nv_parse() {}
    virtual void key();
    char d[28];
    nv_parse(int o, unsigned char *buf, unsigned start, unsigned size) throw(int);
    unsigned bits(unsigned n) throw(int) __asm__("FUN_081817c0");
    void skip(unsigned n) throw(int) __asm__("FUN_08181c40");
};
__asm__(".set _ZN8nv_parseC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZTV8nv_parse, 0x082b836c - 8");

extern const long dts_rates[] __asm__("d_082af3e8");
extern const long dts_freqs[] __asm__("d_082af468");
extern const long dts_chans[] __asm__("d_082af4a8");

struct nv_dts_hdr {
    unsigned char raw[12];
    unsigned sync;
    unsigned ftype : 1;
    unsigned deficit : 5;
    unsigned cpf : 1;
    unsigned nblks : 7;
    unsigned fsize : 14;
    unsigned amode : 6;
    unsigned sfreq : 4;
    unsigned rate : 5;
    unsigned lff : 2;
    unsigned size;
    int bitrate;
    int channels;
    int freq;
    unsigned samples;
};

int nv_dts_hdr_parse(nv_dts_hdr *h, unsigned char *buf) __asm__("FUN_080f31e0");

int nv_dts_hdr_parse(nv_dts_hdr *const h, unsigned char *const buf)
{
    memcpy(h, buf, 11);
    try {
        nv_parse p(0, h->raw, 0, 11);
        h->sync = p.bits(32);
        if (h->sync != 0x7ffe8001)
            return 0;
        h->ftype = p.bits(1);
        h->deficit = p.bits(5);
        if (h->ftype != 1 || h->deficit != 31)
            return 0;
        h->cpf = p.bits(1);
        h->nblks = p.bits(7);
        if (h->nblks < 5)
            return 0;
        h->fsize = p.bits(14);
        if (h->fsize < 95 || h->fsize > 8192)
            return 0;
        h->amode = p.bits(6);
        if (h->amode > 15)
            return 0;
        h->sfreq = p.bits(4);
        if (dts_freqs[h->sfreq] == 0)
            return 0;
        h->rate = p.bits(5);
        p.skip(10);
        h->lff = p.bits(2);
    } catch (int) {
        return 0;
    }
    h->size = h->fsize + 1;
    h->bitrate = dts_rates[h->rate];
    h->freq = dts_freqs[h->sfreq];
    h->channels = dts_chans[h->amode] + (h->lff != 0);
    h->samples = (h->nblks + 1) * 32;
    return 1;
}
