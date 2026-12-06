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

struct CNvAsfParser {
    void *io;
    int state;
    unsigned long long pos;
    char pad16[20];
    unsigned char *cur;
    char pad40[228];
    unsigned min_packet;
    unsigned max_packet;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int ReadVar(unsigned type, unsigned *v) __asm__("FUN_0811fce0");
    int ReadCopy(unsigned n, unsigned char *d) __asm__("FUN_0811fe00");
    int ReadPacket(NvAsfPacket *p) __asm__("FUN_0811e320");

    template <class T> int Read(T *v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        Get(cur, v, sizeof(T));
        return 0;
    }
};

int CNvAsfParser::ReadPacket(NvAsfPacket *p)
{
    p->pos = pos;
    unsigned char b;
    int r = Read(&b);
    if (NV_FAILED(r) || r == 1)
        return r;
    if (b & 0x80) {
        p->ec_len = b & 15;
        p->ec_opaque = (b >> 4) & 1;
        p->ec_type = (b >> 5) & 3;
        p->ec_present = (b >> 7) & 1;
        if (p->ec_type == 0) {
            r = ReadCopy(p->ec_len, p->ec);
            if (NV_FAILED(r) || r == 1)
                return r;
        }
        r = Read(&b);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    p->multi = b & 1;
    p->seq_type = (b >> 1) & 3;
    p->pad_type = (b >> 3) & 3;
    p->len_type = (b >> 5) & 3;
    p->ec_flag = (b >> 7) & 1;
    unsigned char f;
    r = Read(&f);
    if (NV_FAILED(r) || r == 1)
        return r;
    p->repl_type = f & 3;
    p->off_type = (f >> 2) & 3;
    p->obj_type = (f >> 4) & 3;
    p->stream_type = (f >> 6) & 3;
    r = ReadVar(p->len_type, &p->len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadVar(p->seq_type, &p->seq);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadVar(p->pad_type, &p->pad);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&p->send_time);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&p->duration);
    if (NV_FAILED(r) || r == 1)
        return r;
    if (p->len == 0 && min_packet == max_packet)
        p->len = min_packet;
    if (p->multi) {
        unsigned char c;
        r = Read(&c);
        if (NV_FAILED(r) || r == 1)
            return r;
        p->count = c & 63;
        p->pl_len_type = (c >> 6) & 3;
    } else {
        p->count = 1;
        p->pl_len_type = 0;
    }
    return 0;
}
