/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "../nv_file_audio.h"

extern const char s_fa_start_failed[] __asm__("s_082a9a00");

union NvFaTime {
    long long t;
    int w[2];
};

int nv_file_audio_play_start(NvFileAudio *f) __asm__("FUN_080cd5e0");
int nv_file_audio_play_start(NvFileAudio *f)
{
    NvFaScope s(f->notify, f->id, 5);
    f->vt->play_stop(f);
    f->clock->Start(f->start, 9000);
    int r = nv_demux_start(&f->demux);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_fa_start_failed);
        return r;
    }
    f->running = 1;
    ((NvFaTime *)&f->pts)->t = 0x7fffffffffffffffLL;
    return 0;
}
