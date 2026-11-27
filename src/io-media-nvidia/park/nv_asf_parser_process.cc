/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */

static inline bool NV_FAILED(int r) { return r < 0; }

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

int CNvAsfParser::Process()
{
    for (;;) {
        int r;
        cur = buf;
        switch (state) {
        case 1:
            r = Header(&state);
            break;
        case 2:
            r = Object(&state);
            break;
        case 3:
            r = Data(&state);
            break;
        case 4:
            r = Packet(&state);
            break;
        case 5:
            r = Payload(&state);
            break;
        case 0:
        default:
            return 0x8000000a;
        }
        if (NV_FAILED(r))
            return r;
        if (r == 1)
            return r;
        x32 = 0;
        cur = buf;
        if (r == 3)
            return 3;
    }
}

__asm__(".global FUN_08117580\n.set FUN_08117580, _ZN12CNvAsfParser7ProcessEv");
