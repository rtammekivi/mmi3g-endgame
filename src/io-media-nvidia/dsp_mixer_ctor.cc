/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

int dsp_boot_state(void *p);

struct DspMixer {
    DspMixer(void *p);
    ~DspMixer();
    int ready;
    CNvMutex mutex;
    int dev;
    int client;
};

DspMixer::DspMixer(void *p) : ready(0)
{
    dev = dsp_boot_state(p);
    client = 0;
}

DspMixer::~DspMixer()
{
}

__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _Z14dsp_boot_statePv, FUN_08143900");
