/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 memcpy=0x0804524c __udivsi3_i4=0x0804548c */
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
};
__asm__(".set _ZN8nv_parseC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZTV8nv_parse, 0x082b836c - 8");

extern const unsigned long nv_mpa_srate[4][3] __asm__("d_082aef9c");
extern const unsigned nv_mpa_brate[2][3][15] __asm__("d_082aefcc");
extern const unsigned nv_mpa_samples[2][3] __asm__("d_082af134");
extern const unsigned nv_mpa_coef[2][3] __asm__("d_082af14c");
extern const unsigned nv_mpa_slot[3] __asm__("d_082af164");
extern const unsigned nv_mpa_side[2][2] __asm__("d_082af170");

struct NvMpaHdr {
    int x0;
    unsigned sync : 11;
    unsigned version : 2;
    unsigned layer : 2;
    unsigned prot : 1;
    unsigned bitrate : 4;
    unsigned srate : 2;
    unsigned pad : 1;
    unsigned priv : 1;
    unsigned mode : 2;
    unsigned modeext : 2;
    unsigned copy : 1;
    unsigned orig : 1;
    unsigned emph : 2;
    int layer_n;
    int channels;
    unsigned samplerate;
    unsigned bps;
    unsigned samples;
    unsigned size;
    unsigned side;
};

int nv_mpa_hdr_parse(NvMpaHdr *const h, unsigned char *buf) __asm__("FUN_080f1040");
int nv_mpa_hdr_parse(NvMpaHdr *const h, unsigned char *buf)
{
    try {
        memcpy(h, buf, 4);
        nv_parse p(0, buf, 0, 4);
        h->sync = p.bits(11);
        if (h->sync != 0x7ff)
            return 0;
        h->version = p.bits(2);
        if (h->version == 1)
            return 0;
        h->layer = p.bits(2);
        if (h->layer == 0)
            return 0;
        h->prot = p.bits(1);
        h->bitrate = p.bits(4);
        if (h->bitrate == 0 || h->bitrate == 15)
            return 0;
        h->srate = p.bits(2);
        if (h->srate == 3)
            return 0;
        h->pad = p.bits(1);
        h->priv = p.bits(1);
        h->mode = p.bits(2);
        h->modeext = p.bits(2);
        h->copy = p.bits(1);
        h->orig = p.bits(1);
        h->emph = p.bits(2);
        if (h->emph == 2)
            return 0;
    } catch (int) {
        return 0;
    }
    h->layer_n = 4 - h->layer;
    h->channels = h->mode == 3 ? 1 : 2;
    h->samplerate = nv_mpa_srate[h->version][h->srate];
    h->bps = nv_mpa_brate[h->version == 3 ? 0 : 1][3 - h->layer][h->bitrate] * 1000;
    h->samples = nv_mpa_samples[h->version == 3 ? 0 : 1][3 - h->layer];
    h->size = (nv_mpa_coef[h->version == 3 ? 0 : 1][3 - h->layer] * h->bps / h->samplerate + h->pad) * nv_mpa_slot[3 - h->layer];
    h->side = nv_mpa_side[h->version == 3 ? 0 : 1][h->mode == 3 ? 1 : 0];
    return 1;
}
