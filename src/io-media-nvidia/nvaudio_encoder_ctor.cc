/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__("_ZTV13CAudioEncoder = 0x0829bc6c");
__asm__(".set _ZN15INvmEncodeAudio9ICallbackC2Ev, FUN_0804f888");
__asm__(".set _ZN15INvmEncodeAudio9ICallbackD2Ev, FUN_0804f89c");
__asm__(".set _ZN5NvPtrC1Ev, FUN_0804f768");
__asm__(".set _ZN5NvPtrD1Ev, FUN_0804f6ec");
__asm__(".set _ZN5NvPtrptEv, FUN_0804f708");
__asm__(".set _ZN5NvPtradEv, FUN_0804f778");

struct codec;

struct ICodecCb;

struct codec {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int set_callback(ICodecCb *cb);
    virtual void stop();
};

struct NvPtr {
    char c[4];
    NvPtr();
    ~NvPtr();
    codec *operator->();
    codec **operator&();
};

struct INvmEncodeAudio {
    struct ICallback {
        ICallback() throw();
        virtual ~ICallback();
    };
};

struct NvFactoryEntry {
    int id;
    void *create;
};

struct graph_ref;

int nv_succeeded(int r) __asm__("FUN_0804f7d4");
int nv_encoder_create(codec **p) __asm__("FUN_080cf720");
int nv_factory_register(NvFactoryEntry *e, unsigned n) __asm__("FUN_08113660");
extern char nv_fac_a[] __asm__("FUN_080dbe60");
extern char nv_fac_b[] __asm__("FUN_080db460");

struct CAudioEncoder : private INvmEncodeAudio::ICallback {
    virtual void key();
    CAudioEncoder(graph_ref *g);
    ~CAudioEncoder();
    int fd;
    graph_ref *gr;
    NvPtr codec;
};

CAudioEncoder::~CAudioEncoder()
{
    codec->stop();
}

CAudioEncoder::CAudioEncoder(graph_ref *g)
{
    int r;

    r = nv_encoder_create(&codec);
    if (nv_succeeded(r)) {
        {
            NvFactoryEntry e[2] = { { 1, nv_fac_a }, { 36, nv_fac_b } };
            r = nv_factory_register(e, 2);
        }
        if (nv_succeeded(r)) {
            r = codec->set_callback((ICodecCb *)this);
            if (nv_succeeded(r)) {
                gr = g;
                return;
            }
        }
    }
    gr = 0;
}

extern "C" void FUN_08052250(void)
    __attribute__((alias("_ZN13CAudioEncoderC1EP9graph_ref")));
