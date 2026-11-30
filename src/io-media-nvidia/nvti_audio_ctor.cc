/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZTVN14CBuffersClient9ICallbackE, 0x082b7778");
__asm__(".set _ZTVN12CNvAudioNVTI6CAudioE, 0x082b76a0");
__asm__(".set _ZN14CBuffersClientC1EPNS_9ICallbackEj, FUN_08106980");
__asm__(".global FUN_0817af40\n.set FUN_0817af40, _ZN12CNvAudioNVTI6CAudioC2Ev");
__asm__(".global FUN_0817b000\n.set FUN_0817b000, _ZN12CNvAudioNVTI6CAudioC1Ev");

struct CBuffersClient {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void Ready() = 0;
        virtual void Empty() = 0;
    };
    CBuffersClient(ICallback *cb, unsigned n);
    char d[80];
};

struct CNvAudioNVTI {
    struct CAudio : CBuffersClient::ICallback {
        CAudio();
        virtual ~CAudio();
        void Ready();
        void Empty();
        int x4;
        int x8;
        CBuffersClient buffers;
    };
};

CNvAudioNVTI::CAudio::CAudio() : x4(0), buffers(this, 8)
{
}
