/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac */
extern "C" int puts(const char *s);

struct DspMsg {
    int x0;
    int x4;
    unsigned short cmd;
    short pad;
    int ctx;
    int a;
    int b;
    int mem;
};

struct DspChanInfo {
    int kind;
    unsigned int x4;
    unsigned int x8;
    int x12;
    unsigned int rate;
    int x20;
    unsigned int x24;
};

struct DspMemMap {
    int x0;
    int x4;
    int x8;
    int x12;
    void *buf;
    int x20;
    int x24;
    int x28;
};

struct DspRing {
    int x0;
    char *buf;
    int x8;
    int dev;
    int client;
    unsigned int *rdp;
    unsigned int *wrp;
    int addr;
    int x32;
    int x36;
    unsigned int size;
    unsigned int sizew;
    unsigned int sizem1;
    int x52;
    int x56;
    int x60;
    int x64;
    int x68;
    int pad[6];
};

struct DspStream {
    int x0;
    int x4;
    int x8;
    char *buf;
    unsigned int *rdp;
    unsigned int *wrp;
    int x94;
    short x98;
    short x9a;
    short x9c;
    short pad9e;
    int xa0;
    long state;
    long remain;
};

struct DspCodec {
    int id;
    int ch;
    int x8;
    unsigned short type;
    short pad14;
    int x16;
    unsigned short x20;
    short pad22;
    unsigned int size;
    DspRing ring;
    DspStream s;
    char padac[4];
    char sum[16];
    DspChanInfo *ci;
    int mem;
    DspMsg msg;
    DspMemMap *map;
};

struct DspWatch;
struct DspWait {
    int d[2];
};

extern const char s_block[] __asm__("s_082b4078");

void dsp_ring_read(DspCodec *c, char *dst, unsigned int n) __asm__("FUN_081464a0");
int dsp_wait_init(DspWait *t, int a, unsigned int n) __asm__("FUN_08159880");
int dsp_msg_wait(DspWatch *w, int id, int ctx, DspWait *t) __asm__("FUN_08159640");

int dsp_codec_read(DspWatch *w, DspCodec *c, char *dst, unsigned int *plen) __asm__("FUN_08146580");
int dsp_codec_read(DspWatch *w, DspCodec *c, char *dst, unsigned int *plen)
{
    unsigned int hdr[2];
    DspWait t;
    unsigned int want = *plen;
    unsigned int got = 0;
    while (got < want) {
        DspStream *s = &c->s;
        unsigned int wr = *s->wrp;
        unsigned int rd = *s->rdp;
        unsigned int size = c->size;
        unsigned int avail = wr - rd;
        if (wr < rd)
            avail = size - rd + wr;
        if (avail > 64)
            avail -= 64;
        else
            avail = 0;
        if (avail > 7) {
            int state;
            unsigned int remain;
            if (s->remain == 0) {
                dsp_ring_read(c, (char *)hdr, 8);
                state = hdr[0];
                remain = hdr[1];
                s->state = state;
            } else {
                state = s->state;
                remain = s->remain;
            }
            if (state == 1) {
                unsigned int n = remain > avail ? avail : remain;
                unsigned int m = want - got;
                if (m > n)
                    m = n;
                dsp_ring_read(c, dst + got, m);
                remain -= m;
                got += m;
                s->remain = remain;
            } else if (state == 2) {
                s->xa0 = hdr[1];
                s->remain = 0;
            } else if (state == 9) {
                *s->rdp = *s->wrp;
                *plen = got;
                c->s.x9c = 1;
                return 0;
            } else {
                return -1;
            }
        } else {
            dsp_wait_init(&t, 0, c->ci->x24 * 5);
            int r = dsp_msg_wait(w, c->id, c->ring.x32, &t);
            if (r < 0) {
                puts(s_block);
                return r;
            }
        }
    }
    return 0;
}
