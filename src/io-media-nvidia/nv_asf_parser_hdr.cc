/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcmp=0x08045828 */
extern "C" int memcmp(const void *a, const void *b, unsigned int n);

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct NvGuid {
    unsigned char b[16];
    bool operator!=(const NvGuid &o) const { return memcmp(this, &o, 16) != 0; }
};

extern const unsigned char asf_guids[] __asm__("d_082b1ea3");

struct NvAsfObj {
    NvGuid guid;
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
    unsigned count;
    unsigned char r1;
    unsigned char r2;
};

struct NvAsfStream;
struct NvAsfStreamVt {
    void *v[3];
    int (*seek)(NvAsfStream *s, unsigned long long pos);
    int (*header)(NvAsfStream *s, NvAsfObj *o);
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
    char pad44[4];
    NvAsfObj hdr;
    char pad92[0xbc];
    int seekable;
    int x11c;
    int x120;

    int ReadObject(NvAsfObj *o) __asm__("FUN_08119060");
    int ReadHeader(NvAsfObj *o) __asm__("FUN_08119120");
    int Header(int *st) __asm__("FUN_081178e0");
};

int nv_asf_parser_start(CNvAsfParser *p) __asm__("FUN_08117860");
int nv_asf_parser_start(CNvAsfParser *p)
{
    if (__builtin_expect(p->state == 0, 0))
        return 0x8000000a;
    int r = p->io->vt->seek(p->io, 0);
    if (__builtin_expect(NV_SUCCEEDED(r), 1)) {
        p->seekable = 1;
    } else {
        if (r != (int)0x8000000c)
            return r;
        p->seekable = 0;
    }
    p->state = 1;
    p->x11c = 0;
    p->x120 = 0;
    p->pos = 0;
    p->x32 = 0;
    return 0;
}

int CNvAsfParser::Header(int *st)
{
    int r = ReadObject(&hdr);
    if (NV_FAILED(r) || r == 1)
        return r;
    if (__builtin_expect(hdr.guid != *(const NvGuid *)(asf_guids + 1), 0))
        return 0x80000018;
    r = ReadHeader(&hdr);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = io->vt->header(io, &hdr);
    if (NV_FAILED(r))
        return r;
    *st = 2;
    return r;
}
