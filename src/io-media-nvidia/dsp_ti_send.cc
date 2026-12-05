/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac malloc=0x08045300 free=0x08045e64 memset=0x08045954 memcpy=0x0804524c open=0x08045d38 close=0x08045e10 time=0x080459d8 sprintf=0x08045aec */
extern "C" int puts(const char *s);
extern "C" int open(const char *path, int flags, ...);
extern "C" int close(int fd);
extern "C" long time(long *t);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void iom_dbg_line(const char *line, int len);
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

int dsp_ring_write(DspWatch *w, DspCodec *c, unsigned int *pos, const char *src, unsigned int len) __asm__("FUN_081461e0");
int dsp_send_data(DspWatch *w, DspCodec *c, const void *src, unsigned int len, bool valid, int ts) __asm__("FUN_08146320");
int dsp_send_data(DspWatch *w, DspCodec *c, const void *src, unsigned int len, bool valid, int ts)
{
    int rc = 0;
    unsigned int pos = *c->s.wrp;
    int hdr[2];
    if (!valid && ts == 0x4254504d) {
        int fd = open("/HBpersistence/a2dp_nopts", 0);
        if (fd >= 0)
            close(fd);
        else if ((fd = open("/HBpersistence/a2dp_pts0", 0)) >= 0) {
            close(fd);
            valid = true;
            ts = 0;
        } else {
            unsigned int n = c->s.x94;
            valid = true;
            ts = n / 49 * 25 + n % 49 * 25 / 49;
        }
    }
    if ((unsigned int)c->s.x94 < 0x100000) {
        char line[160];
        iom_dbg_line(line, sprintf(line, "t=%ld send type=%x len=%u valid=%d ts=%d sent=%u first=%d\n", time(0), c->type,
                                   len, valid, valid ? ts : 0, c->s.x94, c->s.x98));
    }
    c->s.x94 += len;
    if (c->s.x98) {
        c->s.x98 = 0;
        dsp_codec_cmd(w, c, 0, 11, 0, 0);
    }
    if (valid) {
        hdr[0] = 2;
        hdr[1] = 8;
        dsp_ring_write(w, c, &pos, (const char *)hdr, 8);
        dsp_ring_write(w, c, &pos, (const char *)&ts, 4);
        dsp_ring_write(w, c, &pos, (const char *)&c->s.x94, 4);
    }
    hdr[0] = 1;
    hdr[1] = len;
    dsp_ring_write(w, c, &pos, (const char *)hdr, 8);
    dsp_ring_write(w, c, &pos, (const char *)src, len);
    dsp_sum(src, len, c->sum);
    hdr[0] = 6;
    hdr[1] = 16;
    dsp_ring_write(w, c, &pos, (const char *)hdr, 8);
    rc = dsp_ring_write(w, c, &pos, c->sum, 16);
    *c->s.wrp = pos;
    return rc;
}
