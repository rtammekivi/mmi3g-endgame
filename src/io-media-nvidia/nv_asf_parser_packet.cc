/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvAsfStream;
struct NvAsfStreamVt {
    void *v[35];
    int (*data_end)(NvAsfStream *s);
    int (*packet)(NvAsfStream *s, void *pkt);
    int (*payload)(NvAsfStream *s, void *pl);
};
struct NvAsfStream {
    NvAsfStreamVt *vt;
};

struct NvAsfObj {
    unsigned char guid[16];
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
    unsigned count;
    unsigned char r1;
    unsigned char r2;
};

struct CNvAsfParser {
    NvAsfStream *io;
    int state;
    unsigned long long pos;
    char pad16[32];
    NvAsfObj hdr;
    NvAsfObj dat;
    char pad136[128];
    unsigned flags;
    char pad268[24];
    char pkt[44];
    long x150;
    char pad154[12];
    void *pl;
    char pad164[16];
    long x174;
    char pad178[12];
    long x184;
    char pad188[4];
    long x18c;
    char pad190[4];
    long x194;
    char pad198[16];
    long x1a8;
    long x1ac;
    char pad1b0[8];
    long npkt;
    long npl;
    long x1c0;
    long x1c4;

    int ReadPayload(void *p, void *pl) __asm__("FUN_0811e6a0");
    int Packet(int *st) __asm__("FUN_08118c20");
};

int CNvAsfParser:: Packet(int *st)
{
    int r = ReadPayload(pkt, &pl);
    if (NV_FAILED(r) || r == 1)
        return r;
    pl = pkt;
    r = io->vt->payload(io, &pl);
    if (NV_FAILED(r))
        return r;
    npl++;
    x194 = (long)&pl;
    x1a8 = x174;
    x1ac = x18c;
    x1c0 = x184;
    *st = 5;
    return r;
}
