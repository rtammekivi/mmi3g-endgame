/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: fprintf=0x0804557c _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_file_audio.h"

int nv_file_audio_play_stop(NvFileAudio *f) __asm__("FUN_080cd840");
int nv_file_audio_play_stop(NvFileAudio *f)
{
    NvFaScope s(f->notify, f->id, 6);
    if (!f->running)
        return 0;
    f->clock->Stop();
    nv_demux_stop(&f->demux);
    f->enc.Flush();
    f->running = 0;
    f->pts = 0x7fffffffffffffffLL;
    return 0;
}
