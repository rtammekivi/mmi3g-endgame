/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 _ZdlPv=0x08045420 */
extern "C" void *memset(void *d, int c, unsigned int n);
void operator delete(void *p) throw();

static const long long NV_TIME_INVALID = (long long)0x8000000000000000ULL;
static const long long NV_TIME_MAX = 0x7fffffffffffffffLL;

struct NvPsVInfo {
    int x0;
    int x4;
    int x8;
    int x12;
    int x16;
};

struct NvPsVStream {
    int x0;
    int valid;
    int type;
    NvPsVInfo info;
};

struct NvPsAStream {
    int x0;
    int valid;
    int type;
    int x12;
    int x16;
    float x20;
    float x24;
};

struct NvPsBuf {
    int busy;
    int idx;
    int sub;
    void *stream;
    unsigned char *data;
    unsigned used;
    int x24;
    unsigned char *mem;
    unsigned size;
    long long pts;
    long long dts;
    long long seq;
};

struct NvPsInfo {
    int x0;
    unsigned rate;
};

struct CNvMpegPsParser;

struct NvPsSink;
struct NvPsSinkVt {
    void *v0[2];
    int (*get_size)(NvPsSink *s, void *a, long long *size);
    void *v3[10];
    int (*release)(NvPsSink *s, NvPsBuf *b);
};
struct NvPsSink {
    NvPsSinkVt *vt;
};

struct NvPsFlags {
    int x0[9];
    int x36;
    char pad40[0x150];
    int Open(CNvMpegPsParser *cb) __asm__("FUN_08125080");
    int Close() __asm__("FUN_081250a0");
    int Init() __asm__("FUN_081252e0");
    int Reset() __asm__("FUN_08126220");
    void Destroy() __asm__("FUN_08125060");
};

struct CNvMpegPsParser {
    void *vt;
    NvPsFlags flags;
    char pad17c[20];
    NvPsSink *sink;
    int x194;
    int state;
    void *cur;
    unsigned char inbuf[0x800];
    unsigned char *cur_data;
    unsigned char *cur_end;
    int cur_off;
    long long seq;
    long long x9b4;
    long long pos;
    long long size;
    long long start;
    long long end;
    long long x9dc;
    long long last;
    long long t0;
    long long p0;
    long long time;
    long long rate;
    int xa0c;
    int xa10;
    int xa14;
    int xa18;
    int vdone;
    int adone;
    int has_video;
    int has_audio;
    NvPsBuf bufs[3];
    NvPsInfo info;
    NvPsVStream vs[8];
    NvPsAStream as;

    int Open(NvPsSink *s) __asm__("FUN_08122540");
    int Close() __asm__("FUN_08122580");
    void Reset() __asm__("FUN_08122680");
    int Start() __asm__("FUN_08122760");
    int Init() __asm__("FUN_08122780");
    int GetSize(void *a) __asm__("FUN_081228c0");
    void Restart() __asm__("FUN_08122940");
    void ClearCur();
    void UseInbuf();
    void UseBuf(int i);
};

extern char ps_parser_vt[] __asm__("d_082b236f");

void ps_parser_d2(CNvMpegPsParser *p) __asm__("_ZN15CNvMpegPsParserD2Ev");
void ps_parser_d2(CNvMpegPsParser *p)
{
    p->vt = ps_parser_vt + 9;
    p->flags.Destroy();
    __asm__ __volatile__("");
}

void ps_parser_d1(CNvMpegPsParser *p) __asm__("FUN_081224e0");
void ps_parser_d1(CNvMpegPsParser *p)
{
    p->vt = ps_parser_vt + 9;
    p->flags.Destroy();
    __asm__ __volatile__("");
}

void ps_parser_d0(CNvMpegPsParser *p) __asm__("_ZN15CNvMpegPsParserD0Ev");
void ps_parser_d0(CNvMpegPsParser *p)
{
    p->vt = ps_parser_vt + 9;
    p->flags.Destroy();
    operator delete(p);
}

int CNvMpegPsParser:: Open(NvPsSink *s)
{
    flags.Open(this);
    Init();
    sink = s;
    state = 1;
    return 0;
}

int CNvMpegPsParser:: Close()
{
    int r = flags.Close();
    Reset();
    Init();
    sink = 0;
    state = 0;
    return r;
}

void CNvMpegPsParser:: ClearCur()
{
    cur = 0;
    cur_data = 0;
    cur_end = 0;
    cur_off = 0;
}

void CNvMpegPsParser:: UseInbuf()
{
    cur = inbuf;
    cur_data = inbuf;
    cur_end = inbuf + sizeof(inbuf);
    cur_off = 0;
}

void CNvMpegPsParser:: UseBuf(int i)
{
    NvPsBuf *b = &bufs[i];
    cur = b;
    cur_data = b->mem;
    cur_off = 0;
    cur_end = b->mem + b->size;
}

void CNvMpegPsParser:: Reset()
{
    if (state && sink) {
        for (int i = 0; i < 3; i++) {
            NvPsBuf *b = &bufs[i];
            b->busy = 0;
            b->used = 0;
            if (b->data)
                sink->vt->release(sink, b);
            b->mem = 0;
            b->used = 0;
            b->size = 0;
            b->pts = NV_TIME_INVALID;
        }
        memset(bufs, 0, sizeof(bufs));
    }
    cur = 0;
    cur_data = 0;
    cur_end = 0;
    cur_off = 0;
}

int CNvMpegPsParser:: Start()
{
    Reset();
    return Init();
}

int CNvMpegPsParser:: Init()
{
    x194 = 0;
    cur = 0;
    cur_data = 0;
    cur_end = 0;
    cur_off = 0;
    seq = 0;
    pos = 0;
    size = -1;
    last = -1;
    t0 = 0;
    p0 = 0;
    time = NV_TIME_INVALID;
    rate = NV_TIME_MAX;
    xa0c = 1;
    xa10 = 0;
    xa14 = 1;
    xa18 = 0;
    memset(bufs, 0, sizeof(bufs));
    memset(vs, 0, sizeof(vs));
    memset(&as, 0, sizeof(as));
    memset(&info, 0, sizeof(info));
    adone = 0;
    vdone = 0;
    has_audio = 0;
    has_video = 0;
    for (unsigned i = 0; i < 8; i++)
        vs[i].valid = 0;
    as.valid = 0;
    cur = inbuf;
    cur_data = inbuf;
    cur_end = inbuf + sizeof(inbuf);
    cur_off = 0;
    flags.Init();
    return 0;
}

int CNvMpegPsParser:: GetSize(void *a)
{
    if (__builtin_expect(size == -1, 0)) {
        if (sink->vt->get_size(sink, a, &size) < 0) {
            size = NV_TIME_MAX;
            xa0c = 0;
            return 0x8000000a;
        }
    } else if (size == NV_TIME_MAX)
        return 0x8000000a;
    return 0;
}

void CNvMpegPsParser:: Restart()
{
    flags.Reset();
    xa10 = 0;
    time = NV_TIME_INVALID;
    x194 = 0;
    Reset();
    cur = inbuf;
    cur_data = inbuf;
    cur_end = inbuf + sizeof(inbuf);
    cur_off = 0;
}
