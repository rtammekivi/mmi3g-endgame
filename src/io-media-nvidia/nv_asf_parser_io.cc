/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 _ZdaPv=0x08045984 __ashldi3=0x08295020 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned int n, const std::nothrow_t &) throw();

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

template <class T> static inline void NvRead(unsigned char *&p, T &v, unsigned n = sizeof(T))
{
    v = 0;
    for (unsigned i = 0; i < n; i++)
        v |= (T)*p++ << (i * 8);
}

template <class T> static inline unsigned char *NvPutSwapped(unsigned char *q, T v)
{
    const unsigned char *b = (const unsigned char *)&v;
    for (int i = 0; i < (int)sizeof(T); i++)
        q[i] = b[sizeof(T) - 1 - i];
    return q + sizeof(T);
}

struct NvGuid {
    unsigned char b[16];
};

struct NvAStr {
    const char *p;
    unsigned n;
};

struct NvWStr {
    const unsigned short *p;
    unsigned n;
};

struct NvAsfStream;
struct NvAsfStreamVt {
    void *v[2];
    int (*read)(NvAsfStream *s, unsigned char *buf, unsigned n, unsigned *got);
    int (*seek)(NvAsfStream *s, unsigned long long pos);
};
struct NvAsfStream {
    NvAsfStreamVt *vt;
};

struct NvAsfObjX {
    char pad0[16];
    unsigned long long size;
    char pad24[12];
    unsigned char *data;
};

struct CNvAsfParser {
    NvAsfStream *io;
    int state;
    unsigned long long pos;
    void *cb;
    void *cb_ctx;
    unsigned char *buf;
    unsigned buf_size;
    unsigned filled;
    unsigned char *cur;
    unsigned char *tmp;
    unsigned tmp_size;
    char pad48[168];
    unsigned long long end;
    char pad224[40];
    unsigned flags;
    char pad268[12];
    int seekable;
    int limited;

    int SkipObject(NvAsfObjX *o) __asm__("FUN_0811fa20");
    int Alloc(unsigned n) __asm__("FUN_0811fa80");
    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int Skip(unsigned n, unsigned *got) __asm__("FUN_0811fc20");
    int ReadVar(unsigned type, unsigned *v) __asm__("FUN_0811fce0");
    int ReadBytes(unsigned n, unsigned char **p) __asm__("FUN_0811fd80");
    int ReadCopy(unsigned n, unsigned char *d) __asm__("FUN_0811fe00");
    int ReadWChars(unsigned n, unsigned short **p) __asm__("FUN_0811fe60");
    int ReadDWords(unsigned n, unsigned **p) __asm__("FUN_0811ff40");
    int ReadQWords(unsigned n, unsigned long long **p) __asm__("FUN_08120020");
    int Advance(unsigned n) __asm__("FUN_08120120");
    int ReadAStr(unsigned n, NvAStr *s) __asm__("FUN_08120160");
    int ReadWStr(unsigned n, NvWStr *s) __asm__("FUN_081201e0");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    unsigned LenSize(unsigned type) __asm__("FUN_08120420");

    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(cur, v);
        return 0;
    }
    template <class T> __attribute__((always_inline)) int ReadSwapped(unsigned n, T **p)
    {
        if (n == 0) {
            *p = 0;
            return 0;
        }
        int r = Need(n * sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        *p = (T *)cur;
        unsigned char *q = (unsigned char *)*p;
        while (n--) {
            T v;
            Read(v);
            q = NvPutSwapped(q, v);
        }
        return 0;
    }
};

int CNvAsfParser::SkipObject(NvAsfObjX *o)
{
    o->data = cur;
    int r = Advance(o->size - 24);
    if (NV_FAILED(r) || r == 1)
        return r;
    return 0;
}

int CNvAsfParser::Alloc(unsigned n)
{
    if (n == 0)
        return 0;
    if (tmp) {
        if (__builtin_expect(tmp_size >= n, 0))
            goto ok;
        delete[] tmp;
        tmp = 0;
    }
    tmp = new (std::nothrow) unsigned char[n];
    if (!tmp)
        return 0x80000010;
    tmp_size = n;
ok:
    return 0;
}

int CNvAsfParser::Need(unsigned n, int)
{
    unsigned need = cur - buf + n;
    if (filled >= need)
        return 0;
    unsigned miss = need - filled;
    if (limited && (flags & 1) == 0 && pos + miss > end) {
        if (pos > end)
            return 0x8000001d;
        miss = end - pos;
        if (!miss)
            return 0x8000001c;
    }
    if (buf_size < need) {
        unsigned char *nb = new (std::nothrow) unsigned char[need];
        if (!nb)
            return 0x80000010;
        memcpy(nb, buf, buf_size);
        if (buf)
            delete[] buf;
        cur = nb + (cur - buf);
        buf = nb;
        buf_size = need;
    }
    unsigned got = 0;
    int r = io->vt->read(io, buf + filled, miss, &got);
    pos += got;
    filled += got;
    return r;
}
