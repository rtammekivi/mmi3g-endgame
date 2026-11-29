/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: puts=0x080452ac malloc=0x08045300 free=0x08045e64 time=0x080459d8 sprintf=0x08045aec */
extern "C" int puts(const char *s);
extern "C" long time(long *t);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void iom_dbg_line(const char *line, int len);
extern "C" void *malloc(unsigned int n);
extern "C" void free(void *p);

struct gt_dsp {
    int x0;
    int dev;
    int client;
};

struct gt_chan_info {
    int kind;
};

struct gt_codec {
    int id;
    int ch;
    char pad8[0xc0 - 8];
    gt_chan_info *ci;
};

struct gt_msg {
    int x0;
    int x4;
    unsigned short cmd;
    short pad;
    int ctx;
    int a;
    int b;
    int mem;
};

struct gt_map {
    int x0;
    int x4;
    int x8;
    int x12;
    long long *time;
    int x20;
    int x24;
    int x28;
};

struct gt_clock {
    int id;
    int ctx;
    long long pos;
    float speed;
    int mem;
    gt_msg msg;
    gt_map *map;
};

extern const char gt_s_no_clock[] __asm__("s_082bc4fc");
extern const char gt_s_no_map[] __asm__("s_082bc520");
extern const char gt_s_create_failed[] __asm__("s_082bc548");
extern const char gt_s_attach_failed[] __asm__("s_082bc574");
extern const char gt_s_detach_failed[] __asm__("s_082bc5a0");
extern const char gt_s_start_failed[] __asm__("s_082bc5cc");
extern const char gt_s_speed_failed[] __asm__("s_082bc5f0");
extern const char gt_s_abort_failed[] __asm__("s_082bc618");
extern const char gt_s_destroy_failed[] __asm__("s_082bc63c");

int gt_mem_alloc(int dev, int client) __asm__("FUN_08159000");
int gt_ctx_alloc(gt_dsp *d, int mem, int *id) __asm__("FUN_081598a0");
int gt_mem_map(int dev, int client, int ctx, int addr, int size, gt_map *m) __asm__("FUN_08159300");
void gt_event_free(int dev, int client, int mem) __asm__("FUN_08159600");
int gt_mem_unmap(int dev, int client, int ctx) __asm__("FUN_08159560");
int gt_ctx_free(gt_dsp *d, int id) __asm__("FUN_08159920");
void gt_cache_inval(void *p, unsigned int n) __asm__("FUN_08159860");
int gt_msg_send(gt_dsp *d, int id, gt_msg *m, int b) __asm__("FUN_081596e0");

int gt_clock_cmd(gt_dsp *d, gt_clock *c, unsigned short cmd, unsigned short flags, int a, int b) __asm__("FUN_08226a40");

int nvTiAVSyncCreateClock(gt_dsp *d, gt_clock **out) __asm__("FUN_08226840");
int nvTiAVSyncCreateClock(gt_dsp *d, gt_clock **out)
{
    *out = (gt_clock *)malloc(sizeof(gt_clock));
    if (!*out) {
        puts(gt_s_no_clock);
        return -1;
    }
    (*out)->mem = gt_mem_alloc(d->dev, d->client);
    gt_ctx_alloc(d, (*out)->mem, &(*out)->id);
    if (gt_clock_cmd(d, *out, 0x4000, 0, 0, 0) < 0) {
        gt_event_free(d->dev, d->client, (*out)->mem);
        gt_ctx_free(d, (*out)->id);
        free(*out);
        puts(gt_s_create_failed);
        return -1;
    }
    gt_msg *m = &(*out)->msg;
    (*out)->ctx = m->ctx;
    (*out)->speed = 0.0f;
    (*out)->pos = 0;
    int addr = m->a;
    int size = m->b;
    (*out)->map = (gt_map *)malloc(sizeof(gt_map));
    if (!(*out)->map) {
        puts(gt_s_no_map);
        return -1;
    }
    gt_mem_map(d->dev, d->client, (*out)->ctx, addr, size, (*out)->map);
    return 0;
}

int nvTiAVSyncAttachCodec(gt_dsp *d, gt_clock *c, gt_codec *codec) __asm__("FUN_08226980");
int nvTiAVSyncAttachCodec(gt_dsp *d, gt_clock *c, gt_codec *codec)
{
    int video = codec->ci->kind == 2;
    if (gt_clock_cmd(d, c, 0x4000, 24, codec->ch, video) < 0) {
        puts(gt_s_attach_failed);
        return -1;
    }
    return 0;
}

int nvTiAVSyncDetachCodec(gt_dsp *d, gt_clock *c, gt_codec *codec) __asm__("FUN_082269e0");
int nvTiAVSyncDetachCodec(gt_dsp *d, gt_clock *c, gt_codec *codec)
{
    int video = codec->ci->kind == 2;
    if (gt_clock_cmd(d, c, 0x4000, 26, codec->ch, video) < 0) {
        puts(gt_s_detach_failed);
        return -1;
    }
    return 0;
}

int gt_clock_cmd(gt_dsp *d, gt_clock *c, unsigned short cmd, unsigned short flags, int a, int b)
{
    gt_msg *m = &c->msg;
    m->mem = c->mem;
    m->ctx = c->ctx;
    m->cmd = flags | cmd | 0x8b00;
    m->a = a;
    m->b = b;
    int r = gt_msg_send(d, c->id, m, 0);
    char line[160];
    iom_dbg_line(line, sprintf(line, "t=%ld acmd cmd=%x a=%d b=%d r=%d ra=%d rb=%d\n", time(0), flags | cmd, a, b, r, m->a,
                               m->b));
    return r;
}

int nvTiAVSyncStart(gt_dsp *d, gt_clock *c) __asm__("FUN_08226a80");
int nvTiAVSyncStart(gt_dsp *d, gt_clock *c)
{
    c->speed = 1.0f;
    if (gt_clock_cmd(d, c, 0x4000, 25, (unsigned int)(c->speed * 4.0), 0) < 0)
        puts(gt_s_speed_failed);
    if (gt_clock_cmd(d, c, 0x4000, 4, 0, 0) < 0) {
        puts(gt_s_start_failed);
        return -1;
    }
    return 0;
}

int nvTiAVSyncSetSpeed(gt_dsp *d, gt_clock *c, float speed) __asm__("FUN_08226b40");
int nvTiAVSyncSetSpeed(gt_dsp *d, gt_clock *c, float speed)
{
    c->speed = speed;
    if (gt_clock_cmd(d, c, 0x4000, 25, (unsigned int)(speed * 4.0), 0) < 0) {
        puts(gt_s_speed_failed);
        return -1;
    }
    return 0;
}

int nvTiAVSyncGetSpeed(gt_dsp *d, gt_clock *c, float *speed) __asm__("FUN_08226c00");
int nvTiAVSyncGetSpeed(gt_dsp *d, gt_clock *c, float *speed)
{
    *speed = c->speed;
    return 0;
}

int nvTiAVSyncSetClock(gt_dsp *d, gt_clock *c, long long t) __asm__("FUN_08226c20");
int nvTiAVSyncSetClock(gt_dsp *d, gt_clock *c, long long t)
{
    return 0;
}

int nvTiAVSyncGetClock(gt_dsp *d, gt_clock *c, long long *t) __asm__("FUN_08226c40");
int nvTiAVSyncGetClock(gt_dsp *d, gt_clock *c, long long *t)
{
    gt_cache_inval(c->map->time, 8);
    *t = *c->map->time;
    if (*t - c->pos >= 90000 || *t < c->pos) {
        char line[64];
        c->pos = *t;
        iom_dbg_line(line, sprintf(line, "aclk %d speed=%d\n", (int)*t, (int)(c->speed * 4.0f)));
    }
    if (*t < 0)
        *t = 0;
    return 0;
}

int nvTiAVSyncAbort(gt_dsp *d, gt_clock *c) __asm__("FUN_08226ca0");
int nvTiAVSyncAbort(gt_dsp *d, gt_clock *c)
{
    if (gt_clock_cmd(d, c, 0x4000, 7, 0, 0) < 0) {
        puts(gt_s_abort_failed);
        return -1;
    }
    return 0;
}

int nvTiAVSyncDestroyClock(gt_dsp *d, gt_clock *c) __asm__("FUN_08226d00");
int nvTiAVSyncDestroyClock(gt_dsp *d, gt_clock *c)
{
    if (gt_clock_cmd(d, c, 0x4000, 1, 0, 0) < 0) {
        puts(gt_s_destroy_failed);
        return -1;
    }
    gt_event_free(d->dev, d->client, c->mem);
    gt_mem_unmap(d->dev, d->client, c->ctx);
    free(c->map);
    gt_ctx_free(d, c->id);
    free(c);
    return 0;
}
