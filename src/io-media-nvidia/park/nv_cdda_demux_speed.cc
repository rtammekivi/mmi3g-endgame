/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -fno-if-conversion */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __fpscr_values=0x0837a6b4 _ZSt20__throw_out_of_rangePKc=0x08045cf0 */
#include <vector>

extern "C" void *_Znaj(unsigned int n);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void cdx_trace_tcf(void) __asm__("FUN_081a46e0");

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(cdx_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_cdx_range[] __asm__("s_082b9b08");
extern const char s_cdx_notconf[] __asm__("s_082b9ba8");

struct cdx_track {
    int x0;
    int x4;
    int x8;
    int flags;
};

typedef std::vector<cdx_track> cdx_tracks;

template <class T> static inline T &cdx_at(std::vector<T> &v, unsigned n)
{
    if (n >= v.size())
        std::__throw_out_of_range(s_cdx_range);
    return v[n];
}

struct cdx_unk {
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual int SetNormal(bool normal);
};

struct cdx_format {
    int type;
    int x4;
    int bitrate;
    int channels;
    int rate;
    int bits;
    char pad[0x38 - 0x18];
    int x38;
    char pad2[0x44 - 0x3c];
    int x44;
};

struct cdx_play {
    unsigned start;
    unsigned end;
    unsigned skip;
    unsigned step;
    unsigned mult_cur;
    unsigned mult;
};

struct cdx_demux {
    virtual void v0();
    char pad[0x48 - 4];
    float speed;
    char pad2[0xe8 - 0x4c];
    cdx_tracks tracks;
    cdx_unk *xf4;
    char pad3[0x13c - 0xf8];
    cdx_play play;
    int set_speed(float s) __asm__("FUN_081a3d20");
    int get_format(cdx_format *f) __asm__("FUN_081a3e80");
};

int cdx_demux::set_speed(float s)
{
    speed = s;
    cdx_unk *p = xf4;
    if (p) {
        int r = p->SetNormal(s == 1.0);
        if (r < 0)
            return r;
    }
    if (speed == 1.0) {
        play.step = 0;
        play.skip = 0;
        play.mult = 1;
        play.mult_cur = 1;
        return 0;
    }
    if (speed == 0.0) {
        play.step = 0;
        play.skip = 0;
        play.mult = 0;
        play.mult_cur = 0;
        return 0;
    }
    play.mult = 22;
    if (speed > 0.0)
        play.step = ((unsigned)(speed + 0.99) - 1) * play.mult;
    else if (speed < 0.0)
        play.step = ((unsigned)(-speed + 0.99) + 1) * play.mult;
    play.skip = play.step;
    play.mult_cur = play.mult;
    return 0;
}

int cdx_demux::get_format(cdx_format *f)
{
    if (!f)
        return 0x8000000e;
    if (__builtin_expect(tracks.empty(), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_cdx_notconf);
        return 0x8000000a;
    }
    f->type = 31;
    f->bitrate = 1411200;
    f->channels = 2;
    f->rate = 44100;
    f->bits = 16;
    f->x38 = 0;
    f->x44 = cdx_at(tracks, 0).flags & 1;
    return 0;
}
