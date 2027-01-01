/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac malloc=0x08045300 free=0x08045e64 memset=0x08045954 memcpy=0x0804524c open=0x08045d38 write=0x08045534 close=0x08045e10 time=0x080459d8 sprintf=0x08045aec lseek=0x08045414 clock_gettime=0x08044fac */
extern "C" int puts(const char *s);
extern "C" int open(const char *path, int flags, ...);
extern "C" int write(int fd, const void *buf, unsigned int n);
extern "C" int close(int fd);
extern "C" long lseek(int fd, long off, int whence);
extern "C" int clock_gettime(int id, long *ts);
extern "C" long time(long *t);
extern "C" int sprintf(char *buf, const char *fmt, ...);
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
    int state;
    unsigned int remain;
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
int dsp_msg_wait(DspWatch *w, int id, int ctx, DspWait *t) __asm__("FUN_08159640");
void dsp_sum(const void *p, unsigned int n, char *sum) __asm__("FUN_08159ba0");

extern "C" int iom_dbg_on(void)
{
    static int on;

    if (on == 0) {
        int fd = open("/HBpersistence/iom_dbg", 0);
        on = fd >= 0 ? 1 : 2;
        if (fd >= 0)
            close(fd);
    }
    return on == 1;
}

extern "C" void iom_dbg_line(const char *line, int len)
{
    int fd;

    if (len <= 0 || !iom_dbg_on())
        return;
    fd = open("/fs/tmpfs/iom_dbg.txt", 01 | 010 | 0400, 0666);
    if (fd < 0)
        return;
    if (lseek(fd, 0, 2) < (line[0] == 'm' ? 1200000 : 600000)) {
        char buf[224];
        long ts[2];
        clock_gettime(0, ts);
        if (len > 180)
            len = 180;
        write(fd, buf, sprintf(buf, "%ld.%03ld %.*s", ts[0], ts[1] / 1000000, len, line));
    }
    close(fd);
}

extern "C" int a2dp_queued(void);
static long fill_t;
extern volatile int nv_film_leaving;

int dsp_ring_write(DspWatch *w, DspCodec *c, unsigned int *pos, const char *src, unsigned int len) __asm__("FUN_081461e0");
int dsp_ring_write(DspWatch *w, DspCodec *c, unsigned int *pos, const char *src, unsigned int len)
{
    DspStream *s = &c->s;
    char *buf = s->buf;
    unsigned int size = c->size;
    unsigned int p = *pos;
    unsigned int total = len;
    unsigned int waits = 0;
    while (len) {
        char *dst = buf + p;
        unsigned int rd = *s->rdp;
        unsigned int used = p - rd;
        if (p < rd)
            used = size - rd + p;
        unsigned int space = size - used - 4;
        if (space != 0) {
            unsigned int n = space > len ? len : space;
            len -= n;
            if (dst + n <= buf + size) {
                memcpy(dst, src, n);
                dsp_cache_flush(dst, n);
            } else {
                unsigned int first = buf + size - dst;
                memcpy(dst, src, first);
                dsp_cache_flush(dst, first);
                unsigned int rest = n - first;
                memcpy(buf, src + first, rest);
                dsp_cache_flush(buf, rest);
            }
            src += n;
            p += n;
            if (p >= size)
                p -= size;
        } else {
            DspWait t;
            waits++;
            if (waits == (c->ci->x24 > 100000 ? 20u : 300u)) {
                char line[128];
                iom_dbg_line(line, sprintf(line, "t=%ld dspstall type=%x len=%u left=%u size=%u sent=%u\n", time(0),
                                           c->type, total, len, size, s->x94));
            }
            *s->wrp = p;
            if (nv_film_leaving && c->ci->kind == 2) {
                *pos = p;
                return 0;
            }
            dsp_wait_init(&t, 0, c->ci->x24);
            if (dsp_msg_wait(w, c->id, c->ring.x32, &t) < 0)
                return 0;
        }
    }
    *pos = p;
    if (time(0) - fill_t >= 2) {
        char line[128];
        unsigned int rd = *s->rdp;
        unsigned int used = p >= rd ? p - rd : size - rd + p;
        fill_t = time(0);
        iom_dbg_line(line, sprintf(line, "dspfill type=%x used=%u size=%u q=%d sent=%u\n", c->type, used, size,
                                   a2dp_queued(), s->x94));
    }
    if ((unsigned int)s->x94 <= 0x2000 || (unsigned int)(s->x94 - total) >> 20 != (unsigned int)s->x94 >> 20
        || waits >= (c->ci->x24 > 100000 ? 20u : 300u)) {
        char line[128];
        unsigned int rd = *s->rdp;
        unsigned int used = p >= rd ? p - rd : size - rd + p;
        iom_dbg_line(line, sprintf(line, "t=%ld dsp len=%u waits=%u size=%u used=%u sent=%u\n", time(0), total, waits,
                                   size, used, s->x94));
    }
    return 0;
}
