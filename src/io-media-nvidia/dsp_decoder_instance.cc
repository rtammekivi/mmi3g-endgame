/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZN19CNvDspCodecInstanceC2EPv=0x08143c00 _ZTV21CNvDspDecoderInstance=0x082b3918 _Znaj=0x08044fdc _ZdaPv=0x08045984 _ZdlPv=0x08045420 atexit=0x08045b1c */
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
void dsp_decoder_trace_tcf(void) __asm__("FUN_08143b40");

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
        atexit(dsp_decoder_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_send_failed[] __asm__("s_082b38f4");

int dsp_send_data(int a, int b, void *buf, int len, bool valid, int t) __asm__("FUN_08146320");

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

struct DspSinkInfo {
    int a;
    int b;
    int c;
    int d;
};

struct CNvDspDecoderInstance : CNvDspCodecInstance {
    CNvDspDecoderInstance(void *p);
    virtual void key();
    virtual ~CNvDspDecoderInstance();
    int SetInfo(const DspSinkInfo *i) __asm__("FUN_08143a40");
    int Send(void *buf, int len, int valid, int t) __asm__("FUN_08143a60");
    DspSinkInfo info;
};

CNvDspDecoderInstance::CNvDspDecoderInstance(void *p) : CNvDspCodecInstance(p)
{
    DspSinkInfo *i = &info;
    i->a = 0;
    i->b = 0;
    i->c = 0;
    i->d = 0;
}

int CNvDspDecoderInstance::SetInfo(const DspSinkInfo *i)
{
    info = *i;
    return 0;
}

int CNvDspDecoderInstance::Send(void *buf, int len, int valid, int t)
{
    if (__builtin_expect(x4 == 0, 0))
        return 0x8000000a;
    bool v;
    if (valid)
        v = true;
    else
        v = false;
    if (__builtin_expect(dsp_send_data(x16, x20, buf, len, v, t), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_send_failed);
        return 0x8000000a;
    }
    return 0;
}

void dsp_decoder_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void dsp_decoder_mutex_tcf(void) __asm__("FUN_08143b80");
void dsp_decoder_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

struct DspDecoderRaw {
    const void *vptr;
};

extern const char dsp_decoder_vtbl[] __asm__("d_082b3915");
extern "C" void _ZdlPv(void *p);
void dsp_codec_dtor(DspDecoderRaw *p) __asm__("FUN_08143e00");

void dsp_decoder_dtor(DspDecoderRaw *p) __asm__("FUN_08143ba0");
void dsp_decoder_dtor(DspDecoderRaw *p)
{
    p->vptr = dsp_decoder_vtbl + 11;
    dsp_codec_dtor(p);
    __asm__ volatile("");
}

void dsp_decoder_delete(DspDecoderRaw *p) __asm__("FUN_08143bc0");
void dsp_decoder_delete(DspDecoderRaw *p)
{
    p->vptr = dsp_decoder_vtbl + 11;
    dsp_codec_dtor(p);
    _ZdlPv(p);
}

__asm__(".set _ZN19CNvDspCodecInstanceC2EPv, FUN_08143c00\n\t"
        ".set _ZTV21CNvDspDecoderInstance, d_082b3915 + 3");
