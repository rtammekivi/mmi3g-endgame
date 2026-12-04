/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 memmove=0x080450d8 */
__asm__(".set _ZTV5FsVal, 0x082b8364\n\t.set _ZTV5FsMem, 0x082b8308");
__asm__(".set _ZN5FsMemC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZN5FsVal4BitsEj, FUN_081817c0");
__asm__(".set _ZN5FsMem3SetEPhjj, FUN_08182280");

extern "C" void *memmove(void *d, const void *s, unsigned int n) throw();

struct FsVal {
    virtual ~FsVal() {}
    virtual void ReadBytes(char *buf, int n) throw(int);
    virtual void ReadBytes2(char *buf, int n) throw(int);
    virtual void Match(const char *s, int n) throw(int);
    virtual unsigned U32() throw(int);
    virtual unsigned short U16() throw(int);
    virtual unsigned char U8() throw(int);
    virtual bool Bool() throw(int);
    virtual unsigned Bits(unsigned n) throw(int);
    virtual unsigned BitsLsb(unsigned n) throw(int);
    virtual unsigned BitsMsb(unsigned n) throw(int);
    virtual void SkipBytes(int n) throw(int);
    virtual void SkipBits(unsigned n) throw(int);
    virtual unsigned long long Pos() = 0;
    virtual void Seek(long long pos) throw(int) = 0;
    virtual unsigned Word() = 0;
    virtual void Advance() throw(int) = 0;
    virtual void SetVal(unsigned v, int len);
    unsigned avail;
    unsigned cache;
    int order;
};

struct FsMem : FsVal {
    unsigned char *cur;
    unsigned char *base;
    unsigned char *end;
    unsigned start;
    FsMem(int o, unsigned char *buf, unsigned start, unsigned size) throw(int);
    virtual ~FsMem() {}
    virtual unsigned long long Pos();
    virtual void Seek(long long pos) throw(int);
    virtual unsigned Word();
    virtual void Advance() throw(int);
    virtual void Set(unsigned char *buf, unsigned start, unsigned size) throw(int);
};

extern const int ac3_kbps[] __asm__("d_082b27cc");
#define ac3_rate ((const long *)0x082b2818)
#define ac3_chans ((const long *)0x082b2824)

struct NvAudioInfo {
    int channels;
    int bits;
    int bytes;
    int rate;
    int bitrate;
};

struct NvMpegPsStreamParser {
    long long x0;
    unsigned limit;
    int x12;
    int x16;
    int x20;
    unsigned char id0[3];
    unsigned char id1[3];
    unsigned char id2[3];
    void *owner;
    unsigned need;
    char *buf;
    unsigned size;
    int x52;
    int x56;
    int x60;
    int x64;
    int state;
    unsigned remain;
    int x76;
    int mode;
    int x84;
    char *start;
    char *end;
    char *cur;
    char local[128];
    unsigned cnt;
    int x0e8;
    int x0ec;
    int x0f0[3];
    int x0fc[3];
    int en[3];
    unsigned misses;
    int x118;
    char *pkt;
    int code;
    unsigned short len;
    unsigned char hdrlen;

    int Ac3Info(NvAudioInfo *o) __asm__("FUN_08127440");
};

int NvMpegPsStreamParser::Ac3Info(NvAudioInfo *o)
{
    unsigned char win[8] = { 0 };
    unsigned n = 0;
    while (n < 0x800) {
        memmove(win, win + 1, 7);
        win[7] = start[n];
        n++;
        unsigned char hdr[8];
        *(long long *)hdr = *(long long *)win;
        FsMem m(0, hdr, 0, 8);
        unsigned sync = m.Bits(16);
        if (sync == 0x770b) {
            unsigned char sw[8];
            unsigned short *s = (unsigned short *)hdr, *d = (unsigned short *)sw;
            for (unsigned i = 0; i < 4; i++)
                d[i] = (s[i] & 0xff00) >> 8 | (s[i] & 0xff) << 8;
            m.Set(sw, 0, 8);
            m.Bits(16);
        } else if (sync != 0x0b77)
            continue;
        m.Bits(16);
        unsigned fscod = m.Bits(2);
        if (fscod == 3)
            continue;
        unsigned frmsizecod = m.Bits(6);
        m.Bits(5);
        m.Bits(3);
        unsigned acmod = m.Bits(3);
        if ((acmod & 1) && acmod != 1)
            m.Bits(2);
        if (acmod & 4)
            m.Bits(2);
        if (acmod == 2)
            m.Bits(2);
        unsigned lfe = m.Bits(1);
        o->bitrate = ac3_kbps[frmsizecod >> 1] * 1000;
        o->rate = ac3_rate[fscod];
        o->channels = ac3_chans[acmod] + lfe;
        break;
    }
    return 0;
}
