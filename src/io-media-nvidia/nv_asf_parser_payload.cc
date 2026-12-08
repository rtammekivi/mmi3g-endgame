/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivdi3=0x08045bac */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvAsfStream;
struct NvAsfStreamVt {
    void *v[38];
    int (*data)(NvAsfStream *s, void *pl, unsigned *got);
};
struct NvAsfStream {
    NvAsfStreamVt *vt;
};

template <class T> static inline void Get(unsigned char *&p, T *v, unsigned n)
{
    *v = 0;
    for (unsigned i = 0; i < n; i++)
        *v |= (T)*p++ << (i * 8);
}

struct CNvAsfParser {
    NvAsfStream *io;
    int state;
    unsigned long long pos;
    char pad16[20];
    unsigned char *cur;
    char pad40[24];
    unsigned long long pkt_pos;
    char pad72[0x10c - 72];
    unsigned min_packet;
    unsigned max_packet;
    char pad114[0x140 - 0x114];
    unsigned pkt_flags;
    char pad144[0x15c - 0x144];
    unsigned pl_flags;
    char pad160[0x178 - 0x160];
    unsigned x178;
    char pad17c[0x184 - 0x17c];
    unsigned x184;
    unsigned x188;
    char pad18c[4];
    unsigned char x190;
    char pad191[3];
    char pl[4];
    unsigned long long pl_pos;
    unsigned pl_len;
    unsigned pl_off;
    unsigned x1a8;
    unsigned x1ac;
    long first;
    long last;
    char pad1b8[4];
    unsigned npl;
    unsigned rem;
    unsigned pad;
    int multi;
    unsigned sub;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int Skip(unsigned n, unsigned *got) __asm__("FUN_0811fc20");
    int Payload(int *st) __asm__("FUN_08118cc0");

    template <class T> int Read(T *v, unsigned n)
    {
        int r = Need(n, 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        Get(cur, v, n);
        return 0;
    }
};

int CNvAsfParser::Payload(int *st)
{
    int r;
    if (rem) {
        if (multi && !sub) {
            int e = Read(&sub, 1);
            if (NV_FAILED(e) || e == 1)
                return e;
            x188 = sub;
            rem--;
        }
        unsigned n = rem;
        if (multi && n > sub)
            n = sub;
        unsigned s;
        register unsigned t __asm__("r3");
        if (multi) {
            t = x188;
            s = sub;
        } else {
            t = x184;
            s = rem;
        }
        pl_len = n;
        unsigned off = x178 + (t - s);
        pl_off = off;
        pl_pos = pos;
        first = off == 0;
        last = off + n == x188;
        unsigned got = 0;
        r = io->vt->data(io, pl, &got);
        pos += got;
        rem -= got;
        if (multi) {
            sub -= got;
            if (!sub) {
                x1a8++;
                x1ac += x190;
            }
        }
        if (NV_FAILED(r) || r == 1)
            return r;
        if (got < n) {
            unsigned k = 0;
            r = Skip(n - got, &k);
            rem -= k;
            if (multi) {
                sub -= k;
                if (!sub) {
                    x1a8++;
                    x1ac += x190;
                }
            }
            if (NV_FAILED(r) || r == 1)
                return r;
        }
        if (rem) {
            if (multi && !sub)
                return r;
            return 1;
        }
        if (r == 3)
            return 3;
    }
    int v;
    if ((pkt_flags & 1) && npl < (pl_flags & 63))
        v = 4;
    else {
        if (pad) {
            unsigned k = 0;
            r = Skip(pad, &k);
            pad -= k;
            if (NV_FAILED(r) || r == 1)
                return r;
            if (pad)
                return 1;
        }
        if (min_packet && min_packet == max_packet) {
            unsigned long long d = pos - pkt_pos - 50;
            unsigned long long m = d - d / min_packet * min_packet;
            if (m) {
                unsigned need = min_packet - (unsigned)m;
                unsigned k = 0;
                r = Skip(need, &k);
                need -= k;
                if (NV_FAILED(r) || r == 1)
                    return r;
                if (need)
                    return 1;
            }
        }
        v = 3;
    }
    *st = v;
    return 0;
}
