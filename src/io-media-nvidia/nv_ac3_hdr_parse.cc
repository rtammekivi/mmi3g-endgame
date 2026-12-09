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
    void set(void *buf, unsigned start, unsigned size) throw(int) __asm__("FUN_08182280");
};
__asm__(".set _ZN8nv_parseC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZTV8nv_parse, 0x082b836c - 8");

extern const long ac3_frame_sizes[] __asm__("d_082b065c");
extern const long ac3_bitrates[] __asm__("d_082b0824");
extern const long ac3_rates[] __asm__("d_082b0870");
extern const long ac3_chans[] __asm__("d_082b087c");

struct nv_ac3_hdr {
    unsigned char raw[8];
    unsigned short sync;
    unsigned short crc1;
    unsigned fscod : 2;
    unsigned frmsizecod : 6;
    unsigned bsid : 5;
    unsigned bsmod : 3;
    unsigned acmod : 3;
    unsigned cmixlev : 2;
    unsigned surmixlev : 2;
    unsigned dsurmod : 2;
    unsigned lfeon : 1;
    unsigned size;
    int bitrate;
    int freq;
    int channels;
};

int nv_ac3_hdr_parse(nv_ac3_hdr *h, unsigned char *buf) __asm__("FUN_08104e60");

int nv_ac3_hdr_parse(nv_ac3_hdr *const h, unsigned char *const buf)
{
    memcpy(h, buf, 8);
    try {
        unsigned short tmp[4];
        nv_parse p(0, h->raw, 0, 8);
        h->sync = p.bits(16);
        if (h->sync == 0x770b) {
            for (unsigned i = 0; i < 4; i++) {
                unsigned short w = ((unsigned short *)h->raw)[i];
                tmp[i] = (w & 0xff00) >> 8 | (w & 0xff) << 8;
            }
            p.set(tmp, 0, 8);
            h->sync = p.bits(16);
        } else if (h->sync != 0x0b77)
            return 0;
        h->crc1 = p.bits(16);
        h->fscod = p.bits(2);
        if (h->fscod == 3)
            return 0;
        h->frmsizecod = p.bits(6);
        h->bsid = p.bits(5);
        h->bsmod = p.bits(3);
        h->acmod = p.bits(3);
        if ((h->acmod & 1) && h->acmod != 1)
            h->cmixlev = p.bits(2);
        if (h->acmod & 4)
            h->surmixlev = p.bits(2);
        if (h->acmod == 2)
            h->dsurmod = p.bits(2);
        { unsigned v = (p.bits(1) & 1) << 25; unsigned w = *(unsigned *)((char *)h + 12) & ~(1u << 25); *(unsigned *)((char *)h + 12) = w | v; }
    } catch (int) {
        return 0;
    }
    h->size = ac3_frame_sizes[h->frmsizecod * 3 + 2 - h->fscod] * 2;
    h->bitrate = ac3_bitrates[h->frmsizecod >> 1] * 1000;
    h->freq = ac3_rates[h->fscod];
    h->channels = ac3_chans[h->acmod] + h->lfeon;
    return 1;
}
