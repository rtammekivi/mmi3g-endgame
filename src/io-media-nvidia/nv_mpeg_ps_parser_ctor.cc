/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct NvPsFlags {
    NvPsFlags();
    ~NvPsFlags();
    char d[0x178];
};

struct NvPsSink;

struct CNvMpegPsParser {
    CNvMpegPsParser();
    virtual void key();
    NvPsFlags flags;
    char pad17c[20];
    NvPsSink *sink;
    int x194;
    int state;
    int Init();
};

__asm__(".set _ZN9NvPsFlagsC1Ev, FUN_08125020");
__asm__(".set _ZN9NvPsFlagsD1Ev, FUN_08125060");
__asm__(".set _ZN15CNvMpegPsParser4InitEv, FUN_08122780");
__asm__(".set _ZTV15CNvMpegPsParser, 0x082b2370");
__asm__(".global FUN_081222c0\n.set FUN_081222c0, _ZN15CNvMpegPsParserC2Ev");
__asm__(".global FUN_081223c0\n.set FUN_081223c0, _ZN15CNvMpegPsParserC1Ev");

CNvMpegPsParser::CNvMpegPsParser()
{
    state = 0;
    sink = 0;
    Init();
}
