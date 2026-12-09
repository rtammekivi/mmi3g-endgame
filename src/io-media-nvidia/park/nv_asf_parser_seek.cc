/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-cse-skip-blocks */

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
    int Process();
    int SetCallback(void *f, void *ctx);
    int Seek(unsigned long long p);
    int Header(int *st) __asm__("FUN_081178e0");
    int Object(int *st) __asm__("FUN_08117980");
    int Data(int *st) __asm__("FUN_08118b40");
    int Packet(int *st) __asm__("FUN_08118c20");
    int Payload(int *st) __asm__("FUN_08118cc0");
};

int CNvAsfParser::Seek(unsigned long long p)
{
    int st = state;
    if (p == pos)
        return 0;
    switch (st) {
    case 0:
    case 1:
        return 0x8000000a;
    case 2:
        if (!x120)
            return 0x8000000a;
    case 3:
    case 4:
    case 5:
        break;
    default:
        return 0x8000000a;
    }
    unsigned sz = min_packet;
    if (!sz || max_packet != sz)
        return 0x8000000a;
    unsigned long long base = data_start;
    int r;
    if (__builtin_expect(p >= base + 50, 1)) {
        if ((flags & 1) || p < base + data_size) {
            p -= (p - base - 50) % sz;
            r = io->vt->seek(io, p);
            __asm__ volatile ("" : : "r" (p));
            st = 3;
        } else {
            if (p != base + data_size)
                return 0x8000000a;
            r = io->vt->seek(io, p);
            st = 2;
        }
    } else {
        r = io->vt->seek(io, p);
        st = 3;
    }
    if (r < 0)
        return r;
    state = st;
    pos = p;
    x32 = 0;
    return 0;
}

__asm__(".global FUN_081176c0\n.set FUN_081176c0, _ZN12CNvAsfParser4SeekEy");
