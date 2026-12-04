/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 memmove=0x080450d8 puts=0x080452ac printf=0x0804503c */
__asm__(".set _ZTV5FsVal, 0x082b8364\n\t.set _ZTV5FsMem, 0x082b8308");
__asm__(".set _ZN5FsMemC1EiPhjj, FUN_08181fe0");
__asm__(".set _ZN5FsVal4BitsEj, FUN_081817c0");
__asm__(".set _ZN5FsVal8SkipBitsEj, FUN_08181c40");

extern "C" void *memmove(void *d, const void *s, unsigned int n) throw();
extern "C" int puts(const char *s) throw();
extern "C" {
namespace std {
int printf(const char *fmt, ...);
}
}
using std::printf;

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

extern const char s_peek[] __asm__("s_082b26dc");
extern const char s_active[] __asm__("s_082b26f0");
#define dts_kbps ((const long *)0x082b2844)
#define dts_rate ((const int *)0x082b28c4)
#define dts_chans ((const long *)0x082b2904)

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

    int DtsInfo(NvAudioInfo *o) __asm__("FUN_08127760");
};

int NvMpegPsStreamParser::DtsInfo(NvAudioInfo *o)
{
    unsigned n = 0;
    puts(s_peek);
    unsigned char win[11] = { 0 };
    while (n < 0x800) {
        memmove(win, win + 1, 10);
        win[10] = start[n];
        n++;
        unsigned char hdr[11];
        __builtin_memcpy(hdr, win, 11);
        FsMem m(0, hdr, 0, 11);
        if (m.Bits(32) != 0x7ffe8001)
            continue;
        unsigned ftype = m.Bits(1);
        unsigned deficit = m.Bits(5);
        if (ftype != 1 || deficit != 31)
            continue;
        m.Bits(1);
        if (m.Bits(7) <= 4)
            continue;
        unsigned fsize = m.Bits(14);
        if (fsize < 95 || fsize > 8192)
            continue;
        unsigned amode = m.Bits(6);
        if (amode > 15)
            continue;
        int rate = dts_rate[m.Bits(4)];
        if (rate == 0)
            continue;
        unsigned br = m.Bits(5);
        m.SkipBits(10);
        unsigned lff = m.Bits(2);
        o->bitrate = dts_kbps[br];
        o->rate = rate;
        o->channels = dts_chans[amode] + (lff != 0);
        printf(s_active, rate, o->channels);
        break;
    }
    return 0;
}
