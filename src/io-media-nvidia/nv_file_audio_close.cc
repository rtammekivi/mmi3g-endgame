/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: fprintf=0x0804557c _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_file_audio.h"

int nv_enc_close(NvFaEnc *e) __asm__("FUN_080e04c0");

int nv_file_audio_close(NvFileAudio *f) __asm__("FUN_080ccbe0");
int nv_file_audio_close(NvFileAudio *f)
{
    NvFaScope s(f->notify, f->id, 1);
    f->vt->play_stop(f);
    nv_demux_detach(&f->demux);
    nv_enc_close(&f->enc);
    f->clock->Detach(&f->vt20);
    f->sink = 0;
    return 0;
}
