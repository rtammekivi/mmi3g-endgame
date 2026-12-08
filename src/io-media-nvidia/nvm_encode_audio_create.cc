/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZN15CNvmEncodeAudioC1Ev, FUN_080cffa0");

struct INvmSink;
struct fo_dev {
    int x[1123];
};

struct CNvmEncodeAudio {
    virtual int f0();
    virtual int f1();
    virtual int f2();
    virtual int Release();
    int ref[2];
    fo_dev m_dev;
    union {
        CNvmEncodeAudio *p;
    } m_sink;
    CNvmEncodeAudio();
};

int cdvd_create(void *a, fo_dev *dev, INvmSink **out) __asm__("FUN_0812bfa0");

int nvm_encode_audio_create(void *a, CNvmEncodeAudio **out) __asm__("FUN_080d0780");
int nvm_encode_audio_create(void *a, CNvmEncodeAudio **out)
{
    int r;
    CNvmEncodeAudio *p;
    try {
        p = new (std::nothrow) CNvmEncodeAudio;
    } catch (int e) {
        return e;
    }
    if (!p)
        return 0x80000010;
    INvmSink *sink = 0;
    try {
        r = cdvd_create(a, &p->m_dev, &sink);
    } catch (int e) {
        r = e;
    }
    if (__builtin_expect(r < 0, 1)) {
        if (p) {
            void **vt = *(void ***)p;
            register int (*rel)(CNvmEncodeAudio *) __asm__("r2") = (int (*)(CNvmEncodeAudio *))vt[3];
            rel(p);
        }
        return r;
    }
    p->m_sink.p = (CNvmEncodeAudio *)sink;
    *out = p;
    return 0;
}
