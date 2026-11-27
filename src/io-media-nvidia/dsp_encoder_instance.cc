/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 _ZdlPv=0x08045420 atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
extern char nv_mutex_obj __asm__("d_08380ee0");

void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");
void gs_encoder_trace_tcf(void) __asm__("FUN_08225ea0");

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(gs_encoder_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_recv_failed[] __asm__("s_082bc36c");

int dsp_codec_recv(int w, int c, void *buf, unsigned int *len, unsigned int *ts) __asm__("FUN_08146700");

struct CNvDspCodecInstance {
    CNvDspCodecInstance(void *p);
    virtual void key();
    virtual ~CNvDspCodecInstance();
    int x4;
    int x8;
    int x12;
    int x16;
    int x20;
    int x24;
    int x28;
};

struct CNvDspEncoderInstance : CNvDspCodecInstance {
    CNvDspEncoderInstance(void *p);
    virtual void key();
    virtual ~CNvDspEncoderInstance();
    int Recv(void *buf, unsigned int *len, unsigned long long *ts) __asm__("FUN_08225dc0");
};

CNvDspEncoderInstance::CNvDspEncoderInstance(void *p) : CNvDspCodecInstance(p)
{
}

int CNvDspEncoderInstance::Recv(void *buf, unsigned int *len, unsigned long long *ts)
{
    if (__builtin_expect(x4 == 0, 0))
        return 0x8000000a;
    unsigned int t;
    if (__builtin_expect(dsp_codec_recv(x16, x20, buf, len, &t), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_recv_failed);
        return 0x8000000a;
    }
    *ts = t;
    return 0;
}

void gs_encoder_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void gs_encoder_mutex_tcf(void) __asm__("FUN_08225ee0");
void gs_encoder_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

struct DspEncoderRaw {
    const void *vptr;
};

extern const char dsp_encoder_vtbl[] __asm__("d_082bc38e");
extern "C" void _ZdlPv(void *p);
void dsp_codec_dtor(DspEncoderRaw *p) __asm__("FUN_08143e00");

void dsp_encoder_dtor(DspEncoderRaw *p) __asm__("FUN_08225f00");
void dsp_encoder_dtor(DspEncoderRaw *p)
{
    p->vptr = dsp_encoder_vtbl + 10;
    dsp_codec_dtor(p);
    __asm__ volatile("");
}

void dsp_encoder_delete(DspEncoderRaw *p) __asm__("FUN_08225f20");
void dsp_encoder_delete(DspEncoderRaw *p)
{
    p->vptr = dsp_encoder_vtbl + 10;
    dsp_codec_dtor(p);
    _ZdlPv(p);
}

int dsp_encoder_ret1a(void *p) __asm__("FUN_08225f60");
int dsp_encoder_ret1a(void *p)
{
    return 1;
}

int dsp_encoder_ret1b(void *p) __asm__("FUN_08225f80");
int dsp_encoder_ret1b(void *p)
{
    return 1;
}

__asm__(".set _ZN19CNvDspCodecInstanceC2EPv, FUN_08143c00\n\t"
        ".set _ZTV21CNvDspEncoderInstance, d_082bc38e + 2\n\t"
        ".set FUN_08225da0, _ZN21CNvDspEncoderInstanceC1EPv");
