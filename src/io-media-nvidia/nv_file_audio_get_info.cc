/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove -nopad */
/* asmtree-syms: fprintf=0x0804557c _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_file_audio.h"

extern const char s_fa_info_failed[] __asm__("s_082a99d4");

int nv_file_audio_get_info(NvFileAudio *f, long long *duration) __asm__("FUN_080cd400");
int nv_file_audio_get_info(NvFileAudio *const f, long long *duration)
{
    NvFaScope s(f->notify, f->id, 4);
    NvFaInfo i;
    int r = nv_demux_info(&f->demux, &i);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get(), 1, s_fa_info_failed);
        return r;
    }
    *duration = i.duration;
    return 0;
}
