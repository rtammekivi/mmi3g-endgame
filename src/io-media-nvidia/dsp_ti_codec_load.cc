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
    int pad[9];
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
    char *buf;
    unsigned int *rdp;
    unsigned int *wrp;
    int x94;
    short x98;
    short x9a;
    short x9c;
    char pad9e[2];
    int xa0;
    int state;
    unsigned int remain;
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
int dsp_ctx_alloc(DspWatch *w, int mem, int *id) __asm__("FUN_081598a0");
void dsp_mem_free(int id, int client, int mem) __asm__("FUN_08159600");
int dsp_ctx_free(DspWatch *w, int id) __asm__("FUN_08159920");
int dsp_ring_attach(DspRing *r, int x, DspChanInfo *ci) __asm__("FUN_08159060");
int dsp_mem_map(int id, int client, int a, int addr, int size, DspMemMap *m) __asm__("FUN_08159300");
void dsp_cache_flush(void *p, unsigned int n) __asm__("FUN_08159840");
void dsp_cache_inval(void *p, unsigned int n) __asm__("FUN_08159860");
void dsp_wait_init(DspWait *t, int a, unsigned int n) __asm__("FUN_08159880");
int dsp_msg_wait(DspWatch *w, int id, int ctx, DspWait *t) __asm__("FUN_08159640");
void dsp_sum(const void *p, unsigned int n, char *sum) __asm__("FUN_08159ba0");

int dsp_codec_load(DspWatch *w, const char *name, DspCodec **pc, int (*cb)(void *, int, int), void *arg) __asm__("FUN_08145da0");
int dsp_codec_load(DspWatch *w, const char *name, DspCodec **pc, int (*cb)(void *, int, int), void *arg)
{
    unsigned short type;
    DspChanInfo *ci = (DspChanInfo *)malloc(sizeof(DspChanInfo));
    if (ci == 0) {
        puts(s_chaninfo);
        return -1;
    }
    int r = dsp_codec_info(name, &type, ci);
    if (r < 0) {
        puts(s_get_info);
        return r;
    }
    *pc = (DspCodec *)malloc(sizeof(DspCodec));
    if (*pc == 0) {
        puts(s_context);
        return -1;
    }
    (*pc)->type = type;
    (*pc)->ci = ci;
    (*pc)->mem = dsp_mem_alloc(w->client, w->dev);
    dsp_ctx_alloc(w, (*pc)->mem, &(*pc)->id);
    register int z __asm__("r9") = 0;
    if (dsp_codec_cmd(w, *pc, 0x4000, 0, z, z) < 0) {
        dsp_mem_free(w->client, w->dev, (*pc)->mem);
        dsp_ctx_free(w, (*pc)->id);
        free(*pc);
        puts(s_load_failed);
        return -1;
    }
    DspCodec *c = *pc;
    DspMsg *m = &c->msg;
    c->ch = m->ctx;
    c->x16 = m->a;
    c->x20 = m->b;
    c->map = (DspMemMap *)z;
    if (c->id > 16 || c->ch > 16) {
        puts(s_wrong_id);
        return -1;
    }
    w->slot[c->ch] = c->id;
    w->cb[c->id].fn = cb;
    w->cb[c->id].arg = arg;
    return 0;
}
