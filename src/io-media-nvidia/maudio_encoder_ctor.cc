/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: fprintf=0x0804557c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__("_ZTV13MAudioEncoder = 0x08298100");
__asm__(".set _ZN15INvmEncodeAudio9ICallbackC2Ev, FUN_0804f888");
__asm__(".set _ZN15INvmEncodeAudio9ICallbackD2Ev, FUN_0804f89c");
__asm__(".set _ZN5NvPtrC1Ev, FUN_0804f768");
__asm__(".set _ZN5NvPtrD1Ev, FUN_0804f6ec");
__asm__(".set _ZN5NvPtrptEv, FUN_0804f708");
__asm__(".set _ZN5NvPtradEv, FUN_0804f778");

#define NV_STDERR ((void *)0x08380678)
#define NV_ASSERT(x, line, s) \
    if (x) ; else (fprintf(NV_STDERR, msg_assert, src_file, line, s) && --*(volatile int *)0)

extern const char msg_assert[] __asm__("s_082970f4");
extern const char src_file[] __asm__("s_08296ed4");
extern const char str_succeeded[] __asm__("s_08297114");

extern "C" int fprintf(void *f, const char *fmt, ...);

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

struct MAudioEncoder : private INvmEncodeAudio::ICallback {
    virtual void key();
    MAudioEncoder(graph_ref *g);
    ~MAudioEncoder();
    int fd;
    graph_ref *gr;
    NvPtr codec;
};

MAudioEncoder::~MAudioEncoder()
{
    codec->stop();
}

MAudioEncoder::MAudioEncoder(graph_ref *g)
{
    int r;

    r = nv_encoder_create(&codec);
    NV_ASSERT(nv_succeeded(r), 180, str_succeeded);
    {
        NvFactoryEntry e[2] = { { 1, nv_fac_a }, { 36, nv_fac_b } };
        r = nv_factory_register(e, 2);
    }
    NV_ASSERT(nv_succeeded(r), 183, str_succeeded);
    r = codec->set_callback((ICodecCb *)this);
    NV_ASSERT(nv_succeeded(r), 185, str_succeeded);
    gr = g;
}
