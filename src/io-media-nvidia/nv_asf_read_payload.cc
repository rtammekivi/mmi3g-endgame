/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

template <class T> static inline void Get(unsigned char *&p, T *v, unsigned n)
{
    *v = 0;
    for (unsigned i = 0; i < n; i++)
        *v |= (T)*p++ << (i * 8);
}

struct NvAsfPacket {
    unsigned long long pos;
    unsigned ec_len : 4;
    unsigned ec_opaque : 1;
    unsigned ec_type : 2;
    unsigned ec_present : 1;
    unsigned : 0;
    unsigned char ec[16];
    unsigned multi : 1;
    unsigned seq_type : 2;
    unsigned pad_type : 2;
    unsigned len_type : 2;
    unsigned ec_flag : 1;
    unsigned : 0;
    unsigned repl_type : 2;
    unsigned off_type : 2;
    unsigned obj_type : 2;
    unsigned stream_type : 2;
    unsigned len;
    unsigned seq;
    unsigned pad;
    unsigned send_time;
    unsigned short duration;
    unsigned : 0;
    unsigned count : 6;
    unsigned pl_len_type : 2;
};

struct NvAsfPayload {
    void *pkt;
    unsigned long long pos;
    unsigned char stream;
    unsigned key;
    unsigned obj;
    unsigned off;
    unsigned repl_len;
    unsigned char *repl;
    unsigned len;
    unsigned obj_size;
    unsigned pres_time;
    unsigned char delta;
};

struct CNvAsfParser {
    void *io;
    int state;
    unsigned long long pos;
    char pad16[20];
    unsigned char *cur;
    char pad40[404];
    long x1bc;
    long x1c0;
    long x1c4;
    int multi;
    long x1cc;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int ReadVar(unsigned type, unsigned *v) __asm__("FUN_0811fce0");
    int Advance(unsigned n) __asm__("FUN_08120120");
    unsigned LenSize(unsigned type) __asm__("FUN_08120420");
    int ReadPayload(NvAsfPacket *p, NvAsfPayload *pl) __asm__("FUN_0811e6a0");

    template <class T> int Read(T *v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        Get(cur, v, sizeof(T));
        return 0;
    }
};

int CNvAsfParser::ReadPayload(NvAsfPacket *p, NvAsfPayload *pl)
{
    pl->pos = pos;
    unsigned char b;
    int r = Read(&b);
    if (NV_FAILED(r) || r == 1)
        return r;
    pl->stream = b & 0x7f;
    pl->key = (b >> 7) & 1;
    r = ReadVar(p->obj_type, &pl->obj);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadVar(p->off_type, &pl->off);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadVar(p->repl_type, &pl->repl_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    if (pl->repl_len > 7) {
        r = Read(&pl->obj_size);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(&pl->pres_time);
        if (NV_FAILED(r) || r == 1)
            return r;
        pl->repl = cur;
        r = Advance(pl->repl_len - 8);
        if (NV_FAILED(r) || r == 1)
            return r;
        multi = 0;
    } else if (pl->repl_len == 1) {
        r = Read(&pl->delta);
        if (NV_FAILED(r) || r == 1)
            return r;
        pl->obj_size = 0;
        pl->pres_time = pl->off;
        pl->off = 0;
        multi = 1;
        x1cc = 0;
    } else {
        pl->obj_size = 0;
        pl->pres_time = 0;
        multi = 0;
    }
    if (p->multi) {
        r = ReadVar(p->pl_len_type, &pl->len);
        if (NV_FAILED(r) || r == 1)
            return r;
    } else {
        unsigned h = LenSize(p->len_type) + LenSize(p->seq_type) + LenSize(p->pad_type) + 8;
        if (p->ec_present)
            h += p->ec_len + 1;
        unsigned n = LenSize(p->obj_type) + LenSize(p->off_type) + LenSize(p->repl_type) + pl->repl_len + 1;
        pl->len = p->len - h - n - p->pad;
    }
    if (pl->obj_size == 0)
        pl->obj_size = pl->len;
    return 0;
}
