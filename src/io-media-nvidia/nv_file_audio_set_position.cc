/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove -nopad */
/* asmtree-syms: fprintf=0x0804557c _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_file_audio.h"

extern const char s_fa_info_failed[] __asm__("s_082a99d4");
extern const char s_fa_start_failed[] __asm__("s_082a9a00");
extern const char s_fa_seek_failed[] __asm__("s_082a9a28");
extern const char s_fa_rate_failed[] __asm__("s_082a9a84");

union NvFaTime {
    long long t;
    int w[2];
};

int nv_file_audio_set_position(NvFileAudio *const f, long long pos) __asm__("FUN_080ce340");
int nv_file_audio_set_position(NvFileAudio *const f, long long pos)
{
    NvFaScope s(f->notify, f->id, 8);
    int running = f->running;
    NvFaInfo i;
    int r = nv_demux_info(&f->demux, &i);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_fa_info_failed);
        return r;
    }
    if (!i.seekable || __builtin_expect(pos < 0, 0) || pos >= i.duration)
        return 1;
    long long t = f->start;
    if (running == 1) {
        t = f->clock->Time();
        f->clock->Stop();
        nv_demux_stop(&f->demux);
        f->enc.Flush();
    }
    r = nv_demux_seek(&f->demux, pos, &f->start, t);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_fa_seek_failed);
        return r;
    }
    ((NvFaTime *)&f->pts)->t = 0x7fffffffffffffffLL;
    if (running == 1) {
        float rate;
        r = f->clock->GetRate(&rate);
        if (NV_FAILED(r)) {
            nv_trace_print(nv_trace_get(), 1, s_fa_rate_failed);
            return r;
        }
        if (rate >= 0.0)
            f->clock->Start(f->start, 9000);
        else
            f->clock->Start(f->start, -9000);
        r = nv_demux_start(&f->demux);
        if (NV_FAILED(r)) {
            nv_trace_print(nv_trace_get(), 1, s_fa_start_failed);
            return r;
        }
    }
    return 0;
}
