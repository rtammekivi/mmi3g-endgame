/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZN9gs_avsyncC1EPv=0x08225fc0 _Znaj=0x08044fdc atexit=0x08045b1c _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct fk_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fk_trace fk_trace_obj __asm__("d_083807ac");
extern char fk_trace_guard __asm__("d_0838079c");

void fk_trace_print(fk_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void fk_trace_tcf(void) __asm__("FUN_0817a080");

struct fk_trace_init {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    fk_trace_init() : x0(1), x4(0), level(3), size(0x2000), buf((char *)_Znaj(0x2000)) {}
};

enum fk_trace_tag { fk_trace_place };
inline void *operator new(unsigned int, void *p, fk_trace_tag) { return p; }

static inline fk_trace *fk_trace_get(void)
{
    if (__builtin_expect(fk_trace_guard == 0, 0)) {
        new (&fk_trace_obj, fk_trace_place) fk_trace_init;
        fk_trace_guard = 1;
        atexit(fk_trace_tcf);
    }
    return &fk_trace_obj;
}

extern const char fk_s_inst[] __asm__("s_082b763c");
extern const char fk_s_boot[] __asm__("s_082b766c");

struct fk_listener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual int notify(int id, int ev);
};

void *fk_dsp_get(void) __asm__("FUN_081433c0");
int fk_dsp_boot(void *dsp) __asm__("FUN_081434c0");

struct gs_avsync {
    void *ctx;
    void *clock;

    gs_avsync(void *dsp);
    int Attach(void *codec) __asm__("FUN_08226160");
    int Start() __asm__("FUN_08226360");
};

struct fk_src {
    char pad[0xf0];
    union { void *dsp; int dsp_i; };
    gs_avsync *player;
    union { fk_listener *listener; int listener_i; };
    int id;
    int started;
    void notify(int ev)
    {
        if (listener && id != -1)
            listener->notify(id, ev);
    }
};

int fk_src_attach(fk_src *s, void *codec) __asm__("FUN_08179ac0");
int fk_src_attach(fk_src *s, void *codec)
{
    void *c = codec;
    s->notify(1);
    if (!s->dsp) {
        s->dsp = fk_dsp_get();
        int r = fk_dsp_boot(s->dsp);
        if (r < 0) {
            fk_trace_print(fk_trace_get(), 1, fk_s_boot);
            return r;
        }
    }
    if (!s->player) {
        s->player = new (std::nothrow) gs_avsync(s->dsp);
        if (__builtin_expect(!s->player, 0)) {
            fk_trace_print(fk_trace_get(), 1, fk_s_inst);
            return 0x80000010;
        }
    }
    s->player->Attach(c);
    s->player->Start();
    s->started = 1;
    return 0;
}
