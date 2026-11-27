/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZN8CNvMutexD1Ev=0x08165400 */
struct CNvMutex {
    ~CNvMutex();
    int d[2];
};

struct DspMixer {
    ~DspMixer();
    int ready;
    CNvMutex mutex;
    int dev;
    int client;
};

DspMixer::~DspMixer()
{
}

__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
