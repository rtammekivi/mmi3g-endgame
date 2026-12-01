/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN12CNvAudioNVTI6CAudioD0Ev=FUN_0817b620 -lsda=FUN_0817b620=d_0837c90c */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZTV14CBuffersClient, 0x082b0b20");
__asm__(".set _ZTVN14CBuffersClient9ICallbackE, 0x082b7778");
__asm__(".set _ZTVN12CNvAudioNVTI6CAudioE, 0x082b76a0");

struct CBuffers {
    CBuffers();
    virtual ~CBuffers();
    char d[76];
};

struct CBuffersClient : CBuffers {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void Ready() = 0;
        virtual void Empty() = 0;
    };
    CBuffersClient();
    virtual void key();
};

struct CNvAudioNVTI {
    struct CAudio : CBuffersClient::ICallback {
        CAudio() {}
        void Ready() {}
        void Empty() {}
        int x4;
        int x8;
        CBuffersClient buffers;
    };
};

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nvti_audio_dtor"))) void nvti_audio_dtor(void *p)
{
    new (p) CNvAudioNVTI::CAudio;
}
