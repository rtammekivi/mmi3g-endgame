/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct CNvParseFile {
    struct ICallback {
        virtual int Read() = 0;
        virtual ~ICallback() {}
    };
    CNvParseFile(int mode, ICallback *cb, unsigned size);
    ~CNvParseFile();
    char d[0x40];
};

struct CNvUdf : CNvParseFile::ICallback {
    CNvUdf(int a);
    virtual void key();
    int x4;
    CNvParseFile file;
};

__asm__(".set _ZN12CNvParseFileC1EiPNS_9ICallbackEj, FUN_081828c0");
__asm__(".set _ZTVN12CNvParseFile9ICallbackE, 0x082a8c24");
__asm__(".set _ZTV6CNvUdf, 0x082b8274");
__asm__(".global FUN_0817fce0\n.set FUN_0817fce0, _ZN6CNvUdfC2Ei");
__asm__(".global FUN_0817fda0\n.set FUN_0817fda0, _ZN6CNvUdfC1Ei");

CNvUdf::CNvUdf(int a) : x4(a), file(1, this, 0x800)
{
}
