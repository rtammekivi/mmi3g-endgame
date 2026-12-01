/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc atexit=0x08045b1c _ZN24CNvNetFileVersionRequestC1Ev=0x08284b20 _ZN24CNvNetFileVersionRequestD1Ev=0x08284b60 _ZN24CNvNetFileVersionRequest9SerializeEP9INvBuffer=0x08284ba0 _ZN25CNvNetFileVersionResponseC1Ev=0x08284d00 _ZN25CNvNetFileVersionResponseD1Ev=0x08284d60 _ZN25CNvNetFileVersionResponse11DeserializeEP9INvBuffer=0x08284e20 */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct INvBuffer;

struct INvSerializer {
    virtual void s0() = 0;
};

struct CNvBinarySerializer : INvSerializer {
    virtual void s0();
};

struct INvNetFilePacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetFilePacket() {}
};

struct CNvNetFileVersionRequest : INvNetFilePacket {
    union {
        unsigned m_version;
    };
    CNvBinarySerializer m_ser;
    CNvNetFileVersionRequest();
    virtual ~CNvNetFileVersionRequest();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileVersionResponse : INvNetFilePacket {
    int m_result;
    unsigned m_version;
    CNvBinarySerializer m_ser;
    CNvNetFileVersionResponse();
    virtual ~CNvNetFileVersionResponse();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct hv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};
extern hv_trace hv_trace_obj __asm__("d_083807ac");
extern char hv_trace_guard __asm__("d_0838079c");
void hv_trace_print(hv_trace *t, int level, const char *fmt, ...) throw() __asm__("FUN_080acae0");
void hv_trace_tcf(void) __asm__("FUN_0824ae00");
extern const char hv_s_version[] __asm__("s_082bf408");

static inline hv_trace *hv_trace_get(void)
{
    if (hv_trace_guard == 0) {
        hv_trace *t = &hv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        hv_trace_guard = 1;
        atexit(hv_trace_tcf);
    }
    return &hv_trace_obj;
}

struct hv_conn {
    char x0[24];
    INvBuffer *buf;
};

int hv_conn_call(hv_conn *c) __asm__("FUN_08247600");

int hv_conn_version(hv_conn *const c) __asm__("FUN_08248a20");
int hv_conn_version(hv_conn *const c)
{
    CNvNetFileVersionRequest req;
    CNvNetFileVersionResponse resp;
    req.m_version = 0x200;
    req.Serialize(c->buf);
    int e = hv_conn_call(c);
    if (__builtin_expect(e < 0, 1))
        return e;
    resp.Deserialize(c->buf);
    hv_trace_print(hv_trace_get(), 3, hv_s_version, req.m_version, resp.m_version);
    int s = resp.m_result;
    return s;
}
