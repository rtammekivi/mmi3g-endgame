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

extern const char s_chaninfo[] __asm__("s_082b3f2c");
extern const char s_context[] __asm__("s_082b3f58");
extern const char s_wrong_id[] __asm__("s_082b3f84");
extern const char s_load_failed[] __asm__("s_082b3fb8");
extern const char s_get_info[] __asm__("s_082b3fdc");
extern const char s_init_failed[] __asm__("s_082b400c");
extern const char s_memmap[] __asm__("s_082b402c");
extern const char s_config_failed[] __asm__("s_082b4054");
extern const char s_block[] __asm__("s_082b4078");

void dsp_cache_inval(void *p, unsigned int n) __asm__("FUN_08159860");

void dsp_ring_read(DspCodec *c, char *dst, unsigned int n) __asm__("FUN_081464a0");
void dsp_ring_read(DspCodec *c, char *dst, unsigned int n)
{
    DspStream *s = &c->s;
    char *buf = s->buf;
    unsigned int size = c->size;
    unsigned int rd = *s->rdp;
    char *src = buf + rd;
    if (src + n <= buf + size) {
        dsp_cache_inval(src, n);
        memcpy(dst, src, n);
        rd += n;
    } else {
        unsigned int first = buf + size - src;
        dsp_cache_inval(src, first);
        memcpy(dst, src, first);
        unsigned int rest = n - first;
        dsp_cache_inval(buf, rest);
        memcpy((char *)((int)dst + (int)(buf + size) - (int)src), buf, rest);
        rd = rest;
    }
    if (rd >= size)
        rd = 0;
    *s->rdp = rd;
}
