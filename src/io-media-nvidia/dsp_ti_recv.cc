/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac free=0x08045e64 */
extern "C" int puts(const char *s);
extern "C" void free(void *p);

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
    int x4;
    int x8;
    int x12;
    unsigned int rate;
    int x20;
    unsigned int x24;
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
    char x28[0x88 - 28];
    int x88;
    unsigned int *rdp;
    unsigned int *wrp;
    int x94;
    short x98;
    short x9a;
    short x9c;
    char pad9e[2];
    int xa0;
    char pada4[4];
    int xa8;
    char padac[0xbc - 0xac];
    int xbc;
    DspChanInfo *ci;
    int mem;
    DspMsg msg;
    void *map;
};



struct DspWatch {
    int x0;
    int client;
    int dev;
};

extern const char s_end_failed[] __asm__("s_082b40b8");
extern const char s_unload_failed[] __asm__("s_082b40d8");

int dsp_codec_cmd(DspWatch *w, DspCodec *c, unsigned short cmd, unsigned short flags, int a, int b) __asm__("FUN_081469a0");
void dsp_codec_reset(DspCodec *c) __asm__("FUN_08146a00");
int dsp_codec_read(DspWatch *w, DspCodec *c, void *buf, unsigned int *len) __asm__("FUN_08146580");
void dsp_ring_write(DspWatch *w, DspCodec *c, unsigned int *pos, const void *src, unsigned int len) __asm__("FUN_081461e0");
void dsp_codec_detach(void *p, int x) __asm__("FUN_081594e0");
void dsp_mem_free(int id, int client, int mem) __asm__("FUN_08159600");
int dsp_mem_unmap(int id, int client, int a) __asm__("FUN_08159560");
void dsp_ctx_free(DspWatch *w, int id) __asm__("FUN_08159920");

int dsp_codec_recv(DspWatch *w, DspCodec *c, void *buf, unsigned int *len, int *ts) __asm__("FUN_08146700");
int dsp_codec_recv(DspWatch *w, DspCodec *c, void *buf, unsigned int *len, int *ts)
{
    if (c->x9a) {
        c->x9a = 0;
        dsp_codec_cmd(w, c, 0, 22, 0, 0);
    }
    if (!c->x9c) {
        int r = dsp_codec_read(w, c, buf, len);
        if (r < 0)
            return r;
    } else {
        *len = 0;
        dsp_codec_reset(c);
    }
    *ts = c->xa0;
    return 0;
}

int dsp_codec_end(DspWatch *w, DspCodec *c) __asm__("FUN_081467c0");
int dsp_codec_end(DspWatch *w, DspCodec *c)
{
    unsigned int pos = *c->wrp;
    int hdr[2];
    hdr[0] = 9;
    hdr[1] = 4;
    dsp_ring_write(w, c, &pos, hdr, 8);
    dsp_ring_write(w, c, &pos, &c->x94, 4);
    *c->wrp = pos;
    if (dsp_codec_cmd(w, c, 0x4000, 9, c->x94, 0) < 0) {
        puts(s_end_failed);
        return -1;
    }
    dsp_codec_reset(c);
    return c->msg.a ? -1 : 0;
}

int dsp_codec_unload(DspWatch *w, DspCodec **pc) __asm__("FUN_081468a0");
int dsp_codec_unload(DspWatch *w, DspCodec **pc)
{
    DspCodec *c = *pc;
    char *d = c->x28;
    if (dsp_codec_cmd(w, c, 0x4000, 1, 0, 0) < 0) {
        puts(s_unload_failed);
        return -1;
    }
    dsp_codec_detach(d, (*pc)->x8);
    dsp_mem_free(w->client, w->dev, (*pc)->mem);
    free((*pc)->ci);
    if ((*pc)->map) {
        dsp_mem_unmap(w->client, w->dev, (*pc)->ch);
        free((*pc)->map);
    }
    dsp_ctx_free(w, (*pc)->id);
    free(*pc);
    return 0;
}
