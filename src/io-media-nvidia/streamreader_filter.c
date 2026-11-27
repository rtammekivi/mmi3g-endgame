/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: calloc=0x08045510 strdup=0x080458d0 sprintf=0x08045aec pthread_mutex_init=0x08045d14 pthread_mutex_destroy=0x08045c3c free=0x08045e64 AoGetInterface=0x08045c84 */
struct sr_ops {
    void *f[5];
    long long (*seek)(void *h, long long off, int whence);
    void *f24;
    long long (*size)(void *h);
};

struct sr_stream {
    char *name;
    struct sr_ops *ops;
    void *aoi;
    void *handle;
};

struct sr_iface {
    int (*fn)();
};

struct sr_ext {
    struct sr_stream *stream;
    void *resacc;
    void *f8;
    int pad0[3];
    int m1[2];
    int m2[2];
    int pad1[5];
    int f60;
    long long pos;
    int f72;
    int pad2;
    long long time;
    long long size;
    struct sr_iface *seektime;
    struct sr_iface *streamer;
    int pad3[6];
};

struct sr_info {
    int f0;
    int pad0[257];
    int fmt;
    int f41c;
    int f420;
    int f424;
    int f428;
    int pad1[5];
    int in_flags;
    int out_flags;
    int pad2[4];
    int f458;
    int pad3[5];
};

struct sr_chan {
    int f0;
    char *name;
    int type;
    unsigned flags;
    struct sr_info info;
    void *filter;
    int pad0;
    void *buf;
    void *link;
    struct sr_ext *ext;
    int pad1;
};

struct sr_filter {
    int type;
    char *name;
    int f8;
    struct sr_chan *ch;
    int pad[3];
};

void *calloc(unsigned n, unsigned size);
char *strdup(const char *s);
int sprintf(char *d, const char *f, ...);
int pthread_mutex_init(void *m, void *a);
int pthread_mutex_destroy(void *m);
void free(void *p);
void *AoGetInterface(void *aoi, const char *name, int ver, int x);

long long FUN_0808ddc0(int whence, long long off, long long *out, long long cur, long long size) __asm__("FUN_0808ddc0");
void *FUN_08095b00(void *aoi, const char *name, int ver, int x) __asm__("FUN_08095b00");
void FUN_08096040(void *p) __asm__("FUN_08096040");

extern int sr_count __asm__("d_082c4a18");
extern const char s_reader[] __asm__("s_082a39cc");
extern const char s_rawout[] __asm__("s_082a39dc");
extern const char s_seektime[] __asm__("s_082a39e8");
extern const char s_resacc[] __asm__("s_082a3a00");
extern const char s_streamer[] __asm__("s_082a3a14");

int FUN_0808e0e0(struct sr_filter *h);

int FUN_0808dea0(struct sr_chan *ch, long long time, int whence, long long off)
{
    struct sr_stream *st = ch->ext->stream;
    long long pos;
    int err;

    if (!(ch->info.f458 & 12)) {
        err = FUN_0808ddc0(whence, off, &pos, ch->ext->pos, ch->ext->size);
    } else if (ch->ext->seektime) {
        err = ch->ext->seektime->fn(st, time);
        if (err == 0)
            err = FUN_0808ddc0(whence, off, &pos, ch->ext->pos, ch->ext->size);
    } else {
        pos = st->ops->seek(st->handle, off, whence);
        if (pos >= 0)
            err = 0;
        else
            err = 22;
    }
    if (err == 0) {
        ch->ext->pos = pos;
        ch->ext->time = time;
    }
    return err;
}

struct sr_filter *FUN_0808dfa0(void)
{
    struct sr_filter *h;
    char buf[20];

    h = calloc(1, 28);
    if (h == 0)
        return 0;
    sprintf(buf, s_reader, sr_count++);
    h->name = strdup(buf);
    if (h->name == 0)
        goto fail;
    h->type = 2;
    h->ch = calloc(1, sizeof(struct sr_chan));
    if (h->ch == 0)
        goto fail;
    if ((h->ch->name = strdup(s_rawout)) == 0)
        goto fail;
    if ((h->ch->ext = calloc(1, sizeof(struct sr_ext))) == 0)
        goto fail;
    pthread_mutex_init(h->ch->ext->m1, 0);
    pthread_mutex_init(h->ch->ext->m2, 0);
    h->ch->f0 = 4;
    h->ch->info.f0 = 0;
    h->ch->info.out_flags = 1;
    h->ch->type = 2;
    h->ch->filter = h;
    h->ch->ext->f72 = h->ch->ext->f60 = 16;
    return h;
fail:
    FUN_0808e0e0(h);
    return 0;
}

int FUN_0808e0e0(struct sr_filter *h)
{
    if (h == 0)
        return 22;
    if (h->ch) {
        if (h->ch->name)
            free(h->ch->name);
        if (h->ch->ext) {
            pthread_mutex_destroy(h->ch->ext->m1);
            pthread_mutex_destroy(h->ch->ext->m2);
            free(h->ch->ext);
        }
        free(h->ch);
    }
    if (h->name)
        free(h->name);
    free(h);
    return 0;
}

int FUN_0808e180(struct sr_filter *h, struct sr_stream *st)
{
    struct sr_chan *ch = h->ch;

    if (ch->flags & 1)
        return 0xfad;
    ch->ext->stream = st;
    ch->ext->seektime = AoGetInterface(st->aoi, s_seektime, 100, 0);
    ch->ext->resacc = FUN_08095b00(st->aoi, s_resacc, 100, 0);
    if (st->ops->size(st->handle) > 0)
        ch->ext->size = st->ops->size(st->handle);
    return 0;
}

struct sr_stream *FUN_0808e220(struct sr_filter *h)
{
    if (h == 0)
        return 0;
    return h->ch->ext->stream;
}

struct sr_chan *FUN_0808e260(struct sr_filter *h, int *flag)
{
    struct sr_chan *ch;

    if (h == 0 || flag == 0 || *flag)
        return 0;
    *flag = 1;
    ch = h->ch;
    if (ch->ext->streamer == 0) {
        if ((ch->ext->streamer = FUN_08095b00(ch->ext->stream->aoi, s_streamer, 100, 0))) {
            ch->ext->streamer->fn(ch->ext->stream->handle, &ch->info);
            if (ch->info.f0 == 0)
                ch->flags = 4;
        } else {
            ch->flags = 4;
            ch->info.fmt = 0x1000;
            ch->info.f41c = 1;
            ch->info.f428 = 0;
            ch->info.f424 = 0x300;
            ch->info.f420 = 1;
        }
    }
    return ch;
}

int FUN_0808e320(struct sr_chan *ch)
{
    if (ch->flags & 1)
        return -1;
    ch->flags |= 1;
    return 0;
}

int FUN_0808e360(struct sr_chan *ch)
{
    ch->flags &= ~1;
    if (ch->ext->f8)
        FUN_08096040(ch->ext->f8);
    ch->ext->f8 = 0;
    return 0;
}

int FUN_0808e3a0(struct sr_chan *ch, struct sr_info *out, int *flag)
{
    if (*flag)
        return 0;
    *flag = 1;
    *out = ch->info;
    return 100;
}

int FUN_0808e3e0(void)
{
    return 100;
}

int FUN_0808e400(struct sr_chan *ch, struct sr_info *in)
{
    if (ch == 0 || in == 0)
        return 22;
    if (!(ch->flags & 1))
        return 0xfae;
    if (ch->flags & 8)
        return 0xfb0;
    ch->info = *in;
    ch->flags |= 8;
    return 0;
}
