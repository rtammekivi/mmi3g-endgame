/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned int n, const std::nothrow_t &) throw();

extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];
extern const char nv_ptr_expr[] __asm__("s_082ae484");
extern const char nv_ptr_fmt[] __asm__("s_082ae3c8");
extern const char nv_ptr_file[] __asm__("s_082ae48c");

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_ptr_fmt, nv_ptr_file, l, s) && --*(volatile int *)0))

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

template <class T> struct NvPtr {
    T *m_pT;
    void operator=(T *p)
    {
        if (p != m_pT) {
            delete m_pT;
            m_pT = p;
        }
    }
    void Reset()
    {
        delete m_pT;
        m_pT = 0;
    }
    operator T *() { return m_pT; }
    T *operator->()
    {
        NV_ASSERT(m_pT, nv_ptr_expr, 0xa1);
        return m_pT;
    }
};

struct NvByteArray {
    unsigned char *p;
    NvByteArray(unsigned char *x) : p(x) {}
    operator unsigned char *() { return p; }
    ~NvByteArray()
    {
        if (p)
            delete[] p;
        p = 0;
    }
};

struct FqEv {
    int x[6];
    FqEv();
    ~FqEv();
};
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40\n"
        ".set _ZN4FqEvD1Ev, FUN_0819b1a0");

int nv_ev_init(FqEv *e, int x) __asm__("FUN_0819b8e0");
int nv_ev_start(FqEv *e, const char *name, int a, int b) __asm__("FUN_0819bc60");
int nv_ev_read(FqEv *e, unsigned long long n, unsigned char *buf, unsigned long long *got) __asm__("FUN_0819cb20");

struct NvVqDecInfo {
    int width;
    int height;
    int x8;
    int x12;
    char profile;
    int f20;
    int f24;
    int f28;
    int f32;
    char level;
    union { float aspect; int aspect_bits; };
    float rate;
};

struct INvH264dec {
    virtual int Init(void *cb) = 0;
    virtual int Stop() = 0;
    virtual int Start(int x, int mode) = 0;
    virtual int f3() = 0;
    virtual int f4() = 0;
    virtual int f5() = 0;
    virtual int f6() = 0;
    virtual int GetInfo(int x, NvVqDecInfo *info) = 0;
    virtual int f8() = 0;
    virtual int Parse(unsigned n, unsigned char *buf) = 0;
    virtual int f10() = 0;
    virtual int Flush(int x) = 0;
    virtual int f12() = 0;
    virtual int f13() = 0;
    virtual ~INvH264dec() {}
};

INvH264dec *nv_h264dec_new() __asm__("FUN_08129d80");

struct NvVqEvent {
    char pad[4];
};

int nv_sync_wait(NvVqEvent *e, int t) __asm__("FUN_08165a00");
void ev_reset(NvVqEvent *e) __asm__("FUN_08165ae0");

struct NvVqTimer {
    char pad[24];
};

struct NvVqStream {
    char pad[0x1f0];
};

struct NvVqInfo {
    int x0;
    NvVqTimer timer;
    char *name;
    int type;
    int pts;
    int state;
    int fourcc;
    int width;
    int height;
    float aspect;
    float rate;
};

struct NvVqState {
    int started;
    char profile;
    char pad5[3];
    int f8;
    int f12;
    int f16;
    int f20;
    char level;
    char pad25[3];
    int clock;
    int waiting;
    NvPtr<INvH264dec> dec;
    NvVqEvent ev;
};

struct NvVqHost {
    int x0;
    int x4;
    int cb;
    int sink;
};

struct NvVq {
    char pad[0x7c];
    NvVqHost host;
    NvVqStream stream;
    NvVqInfo info;
    NvVqState st;
};

static inline bool nv_wait_ok(int r)
{
    return r == 1;
}
static inline int nv_vq_res(int ok)
{
    if (ok)
        return 0;
    return 0x8000000f;
}
int nv_vq_probe(NvVq *const q, const char *name, int type) __asm__("FUN_080e70a0");
int nv_vq_probe(NvVq *const q, const char *name, int type)
{
    switch (__builtin_expect(type, 38)) {
    case 12: {
        FqEv ev;
        nv_ev_init(&ev, 0);
        int r = nv_ev_start(&ev, name, 0, 0);
        if (NV_FAILED(r))
            return r;
        unsigned char buf[0x800];
        unsigned long long got;
        r = nv_ev_read(&ev, 0x800, buf, &got);
        if (NV_FAILED(r))
            return r;
        unsigned long long left = got;
        if (left <= 11)
            return 0x8000000a;
        if (buf[0] != 0 || buf[1] != 0 || buf[2] != 1 || buf[3] != 0xb3)
            return 0x8000000a;
        q->info.width = buf[4] << 4 | buf[5] >> 4;
        q->info.height = (buf[5] & 15) << 8 | buf[6];
        int ar = buf[7] >> 4;
        if (ar == 3)
            q->info.aspect = 0.5625f;
        else if (ar == 4)
            q->info.aspect = 0.452488687f;
        else
            q->info.aspect = 0.75f;
        switch (buf[7] & 15) {
        case 1:
            q->info.rate = 23.976024f;
            break;
        case 2:
            q->info.rate = 24.0f;
            break;
        case 3:
            q->info.rate = 25.0f;
            break;
        case 4:
            q->info.rate = 29.97003f;
            break;
        case 5:
        default:
            q->info.rate = 30.0f;
            break;
        case 6:
            q->info.rate = 50.0f;
            break;
        case 7:
            q->info.rate = 59.94006f;
            break;
        case 8:
            q->info.rate = 60.0f;
            break;
        }
        unsigned bitrate = (unsigned)(buf[8] << 16 | buf[9] << 8 | buf[10]) >> 6;
        unsigned char *p = buf + 11;
        left -= 11;
        bool found = false;
        while (!found && left > 3) {
            found = p[0] == 0 && p[1] == 0 && p[2] == 1;
            p++;
            left--;
        }
        int ext = 0;
        if (found && left > 6 && p[2] == 0xb5)
            ext = (p[5] & 31) << 7 | (p[6] & 0xfe) >> 1;
        bitrate |= ext << 18;
        q->st.clock = bitrate * 400;
        return 0;
    }
    case 38: {
        int r;
        NvByteArray buf(new (std::nothrow) unsigned char[0x40000]);
        if (!buf.p)
            return 0x80000010;
        FqEv ev;
        nv_ev_init(&ev, 0);
        r = nv_ev_start(&ev, name, 0, 0);
        if (NV_FAILED(r))
            return r;
        unsigned long long got;
        r = nv_ev_read(&ev, 0x40000, buf, &got);
        if (NV_FAILED(r))
            return r;
        q->st.started = 0;
        ev_reset(&q->st.ev);
        q->st.dec = nv_h264dec_new();
        if (!q->st.dec)
            return 0x80000010;
        r = q->st.dec->Init(&q->host.cb);
        if (NV_FAILED(r)) {
            q->st.dec.Reset();
            return 0x8000000a;
        }
        r = q->st.dec->Start(0, 2);
        if (NV_FAILED(r)) {
            q->st.dec.Reset();
            return 0x8000000a;
        }
        r = q->st.dec->Parse(got, buf);
        if (NV_FAILED(r)) {
            q->st.dec.Reset();
            return 0x8000000a;
        }
        if (!nv_wait_ok(nv_sync_wait(&q->st.ev, 1500)) || !q->st.started) {
            NvVqDecInfo info;
            if (NV_SUCCEEDED(q->st.dec->Flush(2)) && NV_SUCCEEDED(q->st.dec->GetInfo(0, &info))) {
                q->st.started = 1;
                q->st.profile = info.profile;
                q->st.f8 = info.f20;
                q->st.f12 = info.f24;
                q->st.f16 = info.f28;
                q->st.f20 = info.f32;
                q->st.level = info.level;
                q->info.width = info.width;
                q->info.height = info.height;
                q->info.aspect = info.aspect;
                q->info.rate = info.rate;
            }
        }
        q->st.dec->Stop();
        q->st.dec.Reset();
        return nv_vq_res(q->st.started);
    }
    }
    return 0x8000000f;
}
