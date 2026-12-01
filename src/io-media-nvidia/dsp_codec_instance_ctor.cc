/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct hc_Mutex {
    int d[2];
    hc_Mutex();
    ~hc_Mutex();
};

struct DspBoot;
int dsp_boot_state(void *p);

struct CNvDspCodecInstance {
    CNvDspCodecInstance(void *p);
    virtual void key();
    virtual ~CNvDspCodecInstance();
    int Close();
    int x4;
    hc_Mutex mutex;
    int dev;
    int x20;
    int x24;
    int x28;
};

__asm__(".set _ZN8hc_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8hc_MutexD1Ev, FUN_08165400");
__asm__(".set _Z14dsp_boot_statePv, FUN_08143900");
__asm__(".set _ZN19CNvDspCodecInstance5CloseEv, FUN_08144500");
__asm__(".set _ZTV19CNvDspCodecInstance, 0x082b3964");
__asm__(".global FUN_08143c00\n.set FUN_08143c00, _ZN19CNvDspCodecInstanceC2EPv");
__asm__(".global FUN_08143d00\n.set FUN_08143d00, _ZN19CNvDspCodecInstanceC1EPv");
__asm__(".global FUN_08143e00\n.set FUN_08143e00, _ZN19CNvDspCodecInstanceD2Ev");
__asm__(".global FUN_08143ee0\n.set FUN_08143ee0, _ZN19CNvDspCodecInstanceD1Ev");
__asm__(".global FUN_08143fc0\n.set FUN_08143fc0, _ZN19CNvDspCodecInstanceD0Ev");

CNvDspCodecInstance::CNvDspCodecInstance(void *p) : x4(0)
{
    dev = dsp_boot_state(p);
    x20 = 0;
    x28 = 0;
}

CNvDspCodecInstance::~CNvDspCodecInstance()
{
    Close();
}
