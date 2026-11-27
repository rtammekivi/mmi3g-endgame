/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZSt20__throw_out_of_rangePKc=0x08045cf0 */
#include <vector>
#include <algorithm>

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
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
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

extern const char s_cdx_clearing[] __asm__("s_082b9b5c");
extern const char s_cdx_setcont[] __asm__("s_082b9b48");
extern const char s_cdx_setting[] __asm__("s_082b9b7c");
extern const char s_cdx_range[] __asm__("s_082b9b08");
extern const char s_cdx_notconf[] __asm__("s_082b9ba8");

typedef std::vector<unsigned int> cdx_vec4;

template<> cdx_vec4::iterator std::upper_bound<cdx_vec4::iterator, unsigned int>(cdx_vec4::iterator first, cdx_vec4::iterator last, const unsigned int &val);
__asm__(".set _ZSt11upper_boundIN9__gnu_cxx17__normal_iteratorIPjSt6vectorIjSaIjEEEEjET_S7_S7_RKT0_, FUN_081a5900");

static inline unsigned &cdx_at(cdx_vec4 &v, unsigned n)
{
    if (n >= v.size())
        std::__throw_out_of_range(s_cdx_range);
    return v[n];
}

struct cdx_demux {
    virtual void v0();
    char pad[0x118 - 4];
    void *config;
    cdx_vec4 starts;
    cdx_vec4 lengths;
    int x134;
    unsigned pos;
    unsigned start;
    unsigned end;
    int set_continuous_play(int clear) __asm__("FUN_081a3840");
};

int cdx_demux::set_continuous_play(int clear)
{
    if (__builtin_expect(!config, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_cdx_notconf);
        return 0x8000000a;
    }
    if (clear) {
        nv_trace_nop(nv_trace_get(), 3, s_cdx_clearing, s_cdx_setcont);
        start = 0;
        end = 0;
        return 0;
    }
    unsigned idx = (std::upper_bound(starts.begin(), starts.end(), pos) - 1) - starts.begin();
    start = cdx_at(starts, idx);
    end = cdx_at(starts, idx) + cdx_at(lengths, idx);
    nv_trace_nop(nv_trace_get(), 3, s_cdx_setting, s_cdx_setcont, idx, start, end);
    return 0;
}
