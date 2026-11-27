/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern char nvti_audio_static __asm__("d_083823b0");
extern "C" void nvti_audio_static_dtor_fn(void *p);

void nvti_audio_tcf(void) __asm__("FUN_0817b600");
void nvti_audio_tcf(void)
{
    nvti_audio_static_dtor_fn(&nvti_audio_static);
}

__asm__(".set nvti_audio_static_dtor_fn, FUN_0817b7a0 + 0x1e0");
