/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcmp=0x08045828 _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 _ZdaPv=0x08045984 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned int n, const std::nothrow_t &) throw();

extern "C" int memcmp(const void *a, const void *b, unsigned int n);

struct NvGuid {
    unsigned char b[16];
    bool operator==(const NvGuid &o) const;
    bool operator!=(const NvGuid &o) const;
};

bool NvGuid::operator==(const NvGuid &o) const
{
    return memcmp(this, &o, 16) == 0;
}

bool NvGuid::operator!=(const NvGuid &o) const
{
    return memcmp(this, &o, 16) != 0;
}

struct NvAStr {
    const char *p;
    unsigned n;
    const char *Data() const;
    bool operator==(const char *s) const;
};

const char *NvAStr::Data() const
{
    return p;
}

bool NvAStr::operator==(const char *s) const
{
    unsigned k = n;
    const char *q = p;
    while (*s && k) {
        if (*s != *q)
            return false;
        s++;
        q++;
        k--;
    }
    bool r = false;
    if (!*s) {
        if (k == 0)
            r = true;
        else if (k == 1 && *q == 0)
            r = true;
    }
    return r;
}

struct NvWStr {
    const unsigned short *p;
    unsigned n;
    const unsigned short *Data() const;
    bool operator==(const char *s) const;
    bool operator==(const unsigned short *s) const;
};

const unsigned short *NvWStr::Data() const
{
    return p;
}

bool NvWStr::operator==(const char *s) const
{
    unsigned k = n;
    const unsigned short *q = p;
    while (*s && k) {
        if (*s != *q)
            return false;
        s++;
        q++;
        k--;
    }
    bool r = false;
    if (!*s) {
        if (k == 0)
            r = true;
        else if (k == 1 && *q == 0)
            r = true;
    }
    return r;
}

bool NvWStr::operator==(const unsigned short *s) const
{
    unsigned k = n;
    const unsigned short *q = p;
    while (*s && k) {
        if (*s != *q)
            return false;
        s++;
        q++;
        k--;
    }
    bool r = false;
    if (!*s) {
        if (k == 0)
            r = true;
        else if (k == 1 && *q == 0)
            r = true;
    }
    return r;
}

struct NvAsfStream;
struct NvAsfStreamVt {
    void *v[3];
    int (*seek)(NvAsfStream *s, unsigned long long pos);
};
struct NvAsfStream {
    NvAsfStreamVt *vt;
};

struct CNvAsfParser {
    NvAsfStream *io;
    int state;
    unsigned long long pos;
    void *cb;
    void *cb_ctx;
    char *buf;
    unsigned buf_size;
    int x32;
    char *cur;
    char *x40;
    char pad44[20];
    unsigned long long data_start;
    char pad72[36];
    unsigned long long data_size;
    char pad116[148];
    unsigned flags;
    unsigned min_packet;
    unsigned max_packet;
    char pad276[12];
    int x120;

    CNvAsfParser();
    ~CNvAsfParser();
    int Open(NvAsfStream *s);
    int Close();
};

int nv_asf_parser_start(CNvAsfParser *p) __asm__("FUN_08117860");

CNvAsfParser::CNvAsfParser()
{
    io = 0;
    state = 0;
    buf = 0;
    x40 = 0;
}

CNvAsfParser::~CNvAsfParser()
{
    Close();
}

int CNvAsfParser::Open(NvAsfStream *s)
{
    int st = state;
    if (__builtin_expect(st != 0, 0))
        return 0x8000000a;
    io = s;
    buf = new (std::nothrow) char[0x10000];
    if (__builtin_expect(!buf, 0))
        return 0x80000010;
    buf_size = 0x10000;
    state = 1;
    int r = nv_asf_parser_start(this);
    if (__builtin_expect(r >= 0, 0))
        return 0;
    state = st;
    return r;
}

int CNvAsfParser::Close()
{
    void *z = 0;
    io = (NvAsfStream *)z;
    if (x40)
        delete[] x40;
    x40 = (char *)z;
    if (buf)
        delete[] buf;
    buf = (char *)z;
    state = 0;
    return 0;
}

__asm__(".global FUN_08117200\n.set FUN_08117200, _ZNK6NvGuideqERKS_\n"
        ".global FUN_08117220\n.set FUN_08117220, _ZNK6NvGuidneERKS_\n"
        ".global FUN_08117300\n.set FUN_08117300, _ZNK6NvWStreqEPKc\n"
        ".global FUN_08117420\n.set FUN_08117420, _ZN12CNvAsfParserC1Ev\n"
        ".global thunk_FUN_08117500\n.set thunk_FUN_08117500, _ZN12CNvAsfParserD1Ev\n"
        ".global FUN_08117480\n.set FUN_08117480, _ZN12CNvAsfParser4OpenEP11NvAsfStream\n"
        ".global FUN_08117500\n.set FUN_08117500, _ZN12CNvAsfParser5CloseEv");
