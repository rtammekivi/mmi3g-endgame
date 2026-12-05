/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: open=0x08045d38 close=0x08045e10 fprintf=0x0804557c _Znaj=0x08044fdc atexit=0x08045b1c memcpy=0x0804524c strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_file_audio.h"

extern "C" void iom_dbg_line(const char *line, int len);
extern "C" int open(const char *path, int flags, ...);
extern "C" int close(int fd);

extern const char s_fa_demux_failed[] __asm__("s_082a9950");
extern const char s_fa_conf_failed[] __asm__("s_082a997c");
extern const char s_fa_audio_failed[] __asm__("s_082a99a8");

__asm__(".set _ZN8NvFaConfC1Ev, FUN_080e0280");

inline void *operator new(unsigned int, void *p) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf((char *)_Znaj(0x2000)) {}
};

static inline struct nv_trace *nv_trace_init(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nvcap_trace_tcf);
    }
    return &nv_trace_obj;
}

int nv_file_audio_configure(NvFileAudio *const f, const char *url, int arg) __asm__("FUN_080ccee0");
int nv_file_audio_configure(NvFileAudio *const f, const char *url, int arg)
{
    NvFaScope s(f->notify, f->id, 3);
    if (f->running) {
        f->next.assign(url, strlen(url));
        f->next_arg = arg;
        return 0;
    }
    f->started = 0;
    int r = nv_demux_open(&f->demux, url, arg);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_fa_demux_failed);
        return r;
    }
    NvFaConf *conf = &f->conf;
    NvFaConf c;
    memcpy(conf, &c, 94);
    r = nv_demux_conf(&f->demux, conf);
    if (!f->conf.channels || !f->conf.rate)
        return 0x80000018;
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_init(), 1, s_fa_conf_failed);
        return r;
    }
    if (r == 0) {
        r = f->enc.Start(&f->conf);
        if (NV_FAILED(r)) {
            nv_trace_print(nv_trace_get(), 1, s_fa_audio_failed);
            return r;
        }
        f->started = 1;
    }
    f->start = 0;
    f->saved = 0.0f;
    f->pts = 0x7fffffffffffffffLL;
    if (url[0] == 'B' && url[1] == 'T' && url[2] == '@') {
        int fd = open("/HBpersistence/a2dp_rate0", 0);
        if (fd >= 0)
            close(fd);
        else {
            f->speed = 1.0f;
            nv_demux_speed(&f->demux, 0, 1.0f);
            f->clock->SetRate(1.0f);
            iom_dbg_line("configure live rate 1\n", 22);
            return 0;
        }
    }
    f->speed = 0.0f;
    nv_demux_speed(&f->demux, 0, 1.0f);
    f->clock->SetRate(0.0f);
    return 0;
}
