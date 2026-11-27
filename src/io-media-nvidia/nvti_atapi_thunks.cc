/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

struct NvtiRef {
    void *vt;
    int ref;
};

struct NvtiObj;
struct NvtiObjVt {
    void *v[3];
    void (*destroy)(NvtiObj *o);
};
struct NvtiObj {
    NvtiObjVt *vt;
    NvtiRef r;
};

int nvti_atapi_dtor(char *p) __asm__("FUN_0817c4a0");
int nvti_atapi_delete(char *p) __asm__("FUN_0817c640");

void nvti_atapi_trace_tcf(void) __asm__("FUN_0817e080");
void nvti_atapi_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nvti_atapi_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

int nvti_atapi_addref(NvtiObj *o)
{
    NvtiRef *r = &o->r;
    return ++r->ref;
}

int nvti_atapi_addref_v(char *p)
{
    return nvti_atapi_addref((NvtiObj *)(p + ((int *)(*(char **)p - 64))[13]));
}

int nvti_atapi_release(NvtiObj *o) __asm__("FUN_0817e120");
int nvti_atapi_release(NvtiObj *o)
{
    NvtiRef *r = &o->r;
    int n = --r->ref;
    if (n == 0) {
        if (o)
            o->vt->destroy(o);
    }
    return n;
}

int nvti_atapi_release_v(char *p)
{
    return nvti_atapi_release((NvtiObj *)(p + ((int *)(*(char **)p - 64))[12]));
}

int nvti_atapi_dtor_v(char *p)
{
    return nvti_atapi_dtor(p + ((int *)(*(char **)p - 64))[11]);
}

int nvti_atapi_dtor_t(char *p)
{
    return nvti_atapi_dtor(p - 4);
}

int nvti_atapi_delete_v(char *p)
{
    return nvti_atapi_delete(p + ((int *)(*(char **)p - 64))[11]);
}

int nvti_atapi_delete_t(char *p)
{
    return nvti_atapi_delete(p - 4);
}

int nvti_iatapi_unsupported_a(void *p)
{
    return 0x8000000a;
}

int nvti_iatapi_unsupported_b(void *p)
{
    return 0x8000000a;
}

int nvti_iatapi_ret0_a(void *p)
{
    return 0;
}

int nvti_iatapi_ret0_b(void *p)
{
    return 0;
}

void nvti_iatapi_nop(void *p)
{
}

void nvti_irefcount_dtor(void **p)
{
    *p = (void *)0x082a689c;
}

void nvti_irefcount_delete(void **p)
{
    *p = (void *)0x082a689c;
    _ZdlPv(p);
}

void nvti_put_u8(void *w, unsigned char v, unsigned char *out) __asm__("FUN_0817e2e0");
void nvti_put_u8(void *w, unsigned char v, unsigned char *out)
{
    *out = v;
}

void nvti_put_be16(void *w, unsigned short v, unsigned char *out) __asm__("FUN_0817e300");
void nvti_put_be16(void *w, unsigned short v, unsigned char *out)
{
    out[0] = ((unsigned char *)&v)[1];
    out[1] = ((unsigned char *)&v)[0];
}

void nvti_put_be32(void *w, unsigned v, unsigned char *out) __asm__("FUN_0817e320");
void nvti_put_be32(void *w, unsigned v, unsigned char *out)
{
    for (int i = 0; i < 4; i++)
        out[i] = ((unsigned char *)&v)[3 - i];
}

void nvti_put_be64(void *w, unsigned long long v, unsigned char *out) __asm__("FUN_0817e340");
void nvti_put_be64(void *w, unsigned long long v, unsigned char *out)
{
    for (int i = 0; i < 8; i++)
        out[i] = ((unsigned char *)&v)[7 - i];
}

void nvti_put_s8(void *w, signed char v, unsigned char *out) __asm__("FUN_0817e360");
void nvti_put_s8(void *w, signed char v, unsigned char *out)
{
    *out = v;
}

struct NvtiWriter;
struct NvtiWriterVt {
    void (*put_u8)(NvtiWriter *w, unsigned char v, unsigned char *out);
    void (*put_u16)(NvtiWriter *w, unsigned short v, unsigned char *out);
    void (*put_u32)(NvtiWriter *w, unsigned v, unsigned char *out);
    void (*put_u64)(NvtiWriter *w, unsigned long long v, unsigned char *out);
    void *put_s[5];
    void *put_str;
    unsigned char (*get_u8)(NvtiWriter *w, const unsigned char *in);
    unsigned short (*get_u16)(NvtiWriter *w, const unsigned char *in);
    unsigned (*get_u32)(NvtiWriter *w, const unsigned char *in);
    unsigned long long (*get_u64)(NvtiWriter *w, const unsigned char *in);
};
struct NvtiWriter {
    NvtiWriterVt *vt;
};

void nvti_put_s16(NvtiWriter *w, short v, unsigned char *out) __asm__("FUN_0817e380");
void nvti_put_s16(NvtiWriter *w, short v, unsigned char *out)
{
    w->vt->put_u16(w, v, out);
}

void nvti_put_s32(NvtiWriter *w, int v, unsigned char *out) __asm__("FUN_0817e3a0");
void nvti_put_s32(NvtiWriter *w, int v, unsigned char *out)
{
    w->vt->put_u32(w, v, out);
}

void nvti_put_s64(NvtiWriter *w, long long v, unsigned char *out) __asm__("FUN_0817e3c0");
void nvti_put_s64(NvtiWriter *w, long long v, unsigned char *out)
{
    w->vt->put_u64(w, v, out);
}
