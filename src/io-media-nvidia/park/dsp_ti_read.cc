/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac malloc=0x08045300 free=0x08045e64 memset=0x08045954 memcpy=0x0804524c */
extern "C" int puts(const char *s);
extern "C" void *malloc(unsigned int n);
extern "C" void free(void *p);
extern "C" void *memset(void *d, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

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

struct DspCb {
    int (*fn)(void *arg, int ev, int v);
    void *arg;
    int h;
    int x12;
};

struct DspWatch {
    int x0;
    int client;
    int dev;
    int ctx;
    int mem;
    DspMemMap *map;
    void *shm;
    int sem[2];
    int x36;
    unsigned int pending;
    int busy;
    DspCb cb[17];
    int slot[17];
    int thread;
};

struct DspWait {
    int d[2];
};

extern const char s_chaninfo[] __asm__("s_082b3f2c");
extern const char s_context[] __asm__("s_082b3f58");
extern const char s_wrong_id[] __asm__("s_082b3f84");
extern const char s_load_failed[] __asm__("s_082b3fb8");
extern const char s_get_info[] __asm__("s_082b3fdc");
extern const char s_init_failed[] __asm__("s_082b400c");
extern const char s_memmap[] __asm__("s_082b402c");
extern const char s_config_failed[] __asm__("s_082b4054");
extern const char s_block[] __asm__("s_082b4078");

int dsp_codec_cmd(DspWatch *w, DspCodec *c, unsigned short cmd, unsigned short flags, int a, int b) __asm__("FUN_081469a0");
void dsp_codec_reset(DspCodec *c) __asm__("FUN_08146a00");
int dsp_codec_info(const char *name, unsigned short *type, DspChanInfo *ci) __asm__("FUN_08146a40");
int dsp_mem_alloc(int id, int client) __asm__("FUN_08159000");
void dsp_ctx_alloc(DspWatch *w, int mem) __asm__("FUN_081598a0");
void dsp_mem_free(int id, int client, int mem) __asm__("FUN_08159600");
void dsp_ctx_free(DspWatch *w, int id) __asm__("FUN_08159920");
int dsp_ring_attach(DspRing *r, int x, DspChanInfo *ci) __asm__("FUN_08159060");
void dsp_mem_map(int id, int client, int a, int addr, int size, DspMemMap *m) __asm__("FUN_08159300");
void dsp_cache_flush(void *p, unsigned int n) __asm__("FUN_08159840");
void dsp_cache_inval(void *p, unsigned int n) __asm__("FUN_08159860");
void dsp_wait_init(DspWait *t, int a, unsigned int n) __asm__("FUN_08159880");
int dsp_ring_write(DspWatch *w, DspCodec *c, unsigned int *pos, const char *src, unsigned int len) __asm__("FUN_081461e0");
int dsp_msg_wait(DspWatch *w, int id, int ctx, DspWait *t) __asm__("FUN_08159640");
void dsp_sum(const void *p, unsigned int n, char *sum) __asm__("FUN_08159ba0");

void dsp_ring_read(DspCodec *c, char *dst, unsigned int n) __asm__("FUN_081464a0");
void dsp_ring_read(DspCodec *c, char *dst, unsigned int n) __asm__("FUN_081464a0");
void dsp_ring_read(DspCodec *c, char *dst, unsigned int n)
{
    unsigned int size = c->size;
    DspStream *s = &c->s;
    char *buf = s->buf;
    unsigned int rd = *s->rdp;
    char *src = buf + rd;
    __asm__ volatile ("" : : "r" (buf));
    char *end = buf + size;
    if (src + n <= end) {
        dsp_cache_inval(src, n);
        rd += n;
        memcpy(dst, src, n);
        __asm__ volatile ("" : : "r" (end));
    } else {
        rd = end - src;
        dsp_cache_inval(src, rd);
        n -= rd;
        memcpy(dst, src, rd);
        rd = n;
        { int z_; __asm__ volatile ("" : "=z" (z_)); }
        dsp_cache_inval(buf, n);
        __asm__ __volatile__("" : "+r"(dst));
        memcpy((char *)((int)dst + (int)end - (int)src), buf, n);
    }
    if (rd >= size)
        { rd = 0; }
    *s->rdp = rd;
}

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
            { avail = size - rd + wr; }
        if (__builtin_expect(avail > 64, 1))
            { avail -= 64; }
        else
            { avail = 0; }
        if (avail > 7) {
            unsigned int remain = s->remain;
            if (remain == 0) {
                dsp_ring_read(c, (char *)hdr, 8);
                remain = hdr[1];
                __asm__ volatile ("" : : "r" (hdr));
                s->state = hdr[0];
            }
            int state = s->state;
            if (__builtin_expect(!!(state == 1), 0)) {
                unsigned int n = remain > avail ? avail : remain;
                unsigned int m = want - got;
                if (m > n)
                    { m = n; }
                dsp_ring_read(c, dst + got, m);
                remain -= m;
                got += m;
                s->remain = remain;
            } else if (state == 2) {
                s->remain = 0;
                s->xa0 = hdr[1];
            } else if (state == 9) {
                *s->rdp = *s->wrp;
                __asm__ volatile ("" : : "r" (s));
                { register int k_o __asm__("r1") = (int)&((__typeof__(*c) *)0)->s;
                (*(__typeof__(c->s) *)((char *)c + k_o)).x9c = 1;
                }
                *plen = got;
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
