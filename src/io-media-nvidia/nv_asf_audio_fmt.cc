/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcmp=0x08045828 */
extern "C" int memcmp(const void *a, const void *b, unsigned int n);

struct NvGuid {
    unsigned char b[16];
    bool operator!=(const NvGuid &o) const { return memcmp(this, &o, 16) != 0; }
};

extern const unsigned char asf_guids[] __asm__("d_082b1ea3");

struct NvAsfStreamObj {
    NvGuid guid;
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
    NvGuid type;
    NvGuid ecc;
    unsigned long long time_offset;
    unsigned tsd_len;
    unsigned ecc_len;
    unsigned flags;
    unsigned x88;
    unsigned char *tsd;
    unsigned char *ecc_data;
    bool AudioFormat(struct NvWaveFormat *w) const __asm__("FUN_081198c0");
};

struct NvWaveFormat {
    unsigned short tag;
    unsigned short channels;
    unsigned rate;
    unsigned bytes_per_sec;
    unsigned short align;
    unsigned short bits;
    unsigned short extra_len;
    unsigned char *extra;
    bool Wma1(struct NvWma1 *x) const __asm__("FUN_08119a20");
    bool Wma2(struct NvWma2 *x) const __asm__("FUN_08119aa0");
};

struct NvWma1 {
    unsigned short samples_per_block;
    unsigned short options;
};

struct NvWma2 {
    unsigned samples_per_block;
    unsigned short options;
    unsigned super_block_align;
};

template <class T> static inline void Get(unsigned char *&p, T *v, unsigned n)
{
    *v = 0;
    for (unsigned i = 0; i < n; i++)
        *v |= (T)*p++ << (i * 8);
}

bool NvAsfStreamObj:: AudioFormat(NvWaveFormat *w) const
{
    if (type != *(const NvGuid *)(asf_guids + 0x241))
        return false;
    unsigned char *p = tsd;
    Get(p, &w->tag, 2);
    Get(p, &w->channels, 2);
    Get(p, &w->rate, 4);
    Get(p, &w->bytes_per_sec, 4);
    Get(p, &w->align, 2);
    Get(p, &w->bits, 2);
    Get(p, &w->extra_len, 2);
    w->extra = p;
    return true;
}

bool NvWaveFormat:: Wma1(NvWma1 *x) const
{
    if (tag != 0x160)
        return false;
    unsigned char *p = extra;
    Get(p, &x->samples_per_block, 2);
    Get(p, &x->options, 2);
    return true;
}

bool NvWaveFormat:: Wma2(NvWma2 *x) const
{
    if (tag != 0x161)
        return false;
    unsigned char *p = extra;
    Get(p, &x->samples_per_block, 4);
    Get(p, &x->options, 2);
    Get(p, &x->super_block_align, 4);
    return true;
}
