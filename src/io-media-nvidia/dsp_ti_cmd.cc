/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac strcmp=0x08045a50 time=0x080459d8 sprintf=0x08045aec */
extern "C" int puts(const char *s);
extern "C" long time(long *t);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void iom_dbg_line(const char *line, int len);
extern "C" int strcmp(const char *a, const char *b);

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
    char pad28[0x88 - 28];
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
    char padac[0xc0 - 0xac];
    DspChanInfo *ci;
    int mem;
    DspMsg msg;
    void *map;
};

struct DspWatch;

int dsp_msg_send(DspWatch *w, int id, DspMsg *m, int b) __asm__("FUN_081596e0");

extern const char s_mp2v[] __asm__("s_082b40f8");
extern const char s_mpg4[] __asm__("s_082b4100");
extern const char s_pcm[] __asm__("s_082b4108");
extern const char s_mp3dec[] __asm__("s_082b410c");
extern const char s_mp3enc[] __asm__("s_082b4114");
extern const char s_ac3dec[] __asm__("s_082b411c");
extern const char s_wmadec[] __asm__("s_082b4124");
extern const char s_div3[] __asm__("s_082b412c");
extern const char s_dtsdec[] __asm__("s_082b4134");
extern const char s_aacdec[] __asm__("s_082b413c");
extern const char s_sbcenc[] __asm__("s_082b4144");
extern const char s_wmvdec[] __asm__("s_082b414c");
extern const char s_h264bp[] __asm__("s_082b4154");
extern const char s_h264mp[] __asm__("s_082b4160");
extern const char s_sbcdec[] __asm__("s_082b416c");
extern const char s_unsupported[] __asm__("s_082b4174");
extern const char s_start_failed[] __asm__("s_082b41b4");
extern const char s_abort_failed[] __asm__("s_082b41d4");

int dsp_codec_cmd(DspWatch *w, DspCodec *c, unsigned short cmd, unsigned short flags, int a, int b) __asm__("FUN_081469a0");
int dsp_codec_cmd(DspWatch *w, DspCodec *c, unsigned short cmd, unsigned short flags, int a, int b)
{
    DspMsg *m = &c->msg;
    m->mem = c->mem;
    m->ctx = c->ch;
    m->cmd = flags | (cmd | c->type) | 0x8000;
    m->a = a;
    m->b = b;
    int r = dsp_msg_send(w, c->id, m, 0);
    char line[160];
    iom_dbg_line(line, sprintf(line, "t=%ld ccmd type=%x cmd=%x a=%d b=%d r=%d ra=%d rb=%d\n", time(0), c->type,
                               flags | cmd, a, b, r, m->a, m->b));
    return r;
}

void dsp_codec_reset(DspCodec *c) __asm__("FUN_08146a00");
void dsp_codec_reset(DspCodec *c)
{
    c->x98 = 1;
    c->x94 = 0;
    c->x9a = 1;
    c->xa0 = 0;
    c->x9c = 0;
    c->xa8 = 0;
}

int dsp_codec_info(const char *name, unsigned short *type, DspChanInfo *ci) __asm__("FUN_08146a40");
int dsp_codec_info(const char *name, unsigned short *type, DspChanInfo *ci)
{
    unsigned short t;
    int kind;
    if (strcmp(name, s_mp2v) == 0) {
        t = 0x600;
        kind = 2;
    } else if (strcmp(name, s_mpg4) == 0) {
        t = 0x500;
        kind = 2;
    } else if (strcmp(name, s_pcm) == 0) {
        t = 0x100;
        kind = 1;
    } else if (strcmp(name, s_mp3dec) == 0) {
        t = 0x400;
        kind = 0;
    } else if (strcmp(name, s_mp3enc) == 0) {
        t = 0xa00;
        kind = 1;
    } else if (strcmp(name, s_ac3dec) == 0) {
        t = 0x200;
        kind = 0;
    } else if (strcmp(name, s_wmadec) == 0) {
        t = 0x900;
        kind = 0;
    } else if (strcmp(name, s_div3) == 0) {
        t = 0xe00;
        kind = 2;
    } else if (strcmp(name, s_dtsdec) == 0) {
        t = 0x1200;
        kind = 0;
    } else if (strcmp(name, s_aacdec) == 0) {
        t = 0x1300;
        kind = 0;
    } else if (strcmp(name, s_sbcenc) == 0) {
        t = 0x1500;
        kind = 1;
    } else if (strcmp(name, s_wmvdec) == 0) {
        t = 0xf00;
        kind = 2;
    } else if (strcmp(name, s_h264bp) == 0) {
        t = 0x1000;
        kind = 2;
    } else if (strcmp(name, s_h264mp) == 0) {
        t = 0x1100;
        kind = 2;
    } else if (strcmp(name, s_sbcdec) == 0) {
        t = 0x1600;
        kind = 0;
    } else {
        puts(s_unsupported);
        return -1;
    }
    *type = t;
    ci->kind = kind;
    if (kind == 0) {
        ci->x12 = 2;
        ci->rate = 0x10000;
        ci->x20 = 10;
    } else if (kind == 1 || kind == 2) {
        ci->x12 = 1;
        ci->rate = 0x140000;
        ci->x20 = 10;
    }
    ci->x24 = 5 * (2048000000u / ci->rate);
    return 0;
}

int dsp_codec_start(DspWatch *w, DspCodec *c) __asm__("FUN_08146c40");
int dsp_codec_start(DspWatch *w, DspCodec *c)
{
    if (dsp_codec_cmd(w, c, 0x4000, 4, 0, 0) < 0) {
        puts(s_start_failed);
        return -1;
    }
    return 0;
}

void dsp_codec_fill(DspCodec *c, unsigned int *n) __asm__("FUN_08146ca0");
void dsp_codec_fill(DspCodec *c, unsigned int *n)
{
    unsigned int size = c->size;
    unsigned int wr = *c->wrp;
    unsigned int rd = *c->rdp;
    if (wr >= rd)
        *n = wr - rd;
    else
        *n = wr + (size - rd);
}

int dsp_codec_abort(DspWatch *w, DspCodec *c) __asm__("FUN_08146ce0");
int dsp_codec_abort(DspWatch *w, DspCodec *c)
{
    unsigned int used;
    char line[96];
    dsp_codec_fill(c, &used);
    iom_dbg_line(line, sprintf(line, "dspabort type=%x used=%u size=%u sent=%u\n", c->type, used, c->size, c->x94));
    if (dsp_codec_cmd(w, c, 0x4000, 7, 0, 0) < 0) {
        puts(s_abort_failed);
        return -1;
    }
    dsp_codec_reset(c);
    return 0;
}
