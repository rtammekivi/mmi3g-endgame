/* asmtree-cflags: -O0 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(lvl, fmt, ...) \
    if (DBG->verbose > (lvl)) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

#define alloca(n) ((((n) + 3) & ~3) < __stackavail() ? __builtin_alloca(n) : 0)

extern const char *bt_codecs[] __asm__("d_082c4378");

struct nv_conf {
    nv_conf();
    int a;
    int b;
    int c;
    int uid;
};

struct vec {
    char b[4];
};

struct nv_owner {
    int x[3];
};

struct nv_sink {
    int x;
};

struct nv_cdda_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int open(struct nv_sink *s);
    virtual void v5();
    virtual int set_conf(struct nv_conf *c);
    virtual int configure(const char *dev, int track, int x);
    virtual int get_toc(void *toc);
};

struct nv_file_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int open(struct nv_owner *o);
    virtual void v5();
    virtual int set_conf(struct nv_conf *c);
    virtual int configure(const char *url, int fmt);
    virtual int get_duration(unsigned long long *d);
};

struct nv_graph : nv_owner, nv_sink {
    char pad[20 - 16];
    struct nv_file_src *audio;
    void *video;
    struct nv_cdda_src *cdda;
    char toc[52 - 32];
    struct vec tracks;
    char pad2[64 - 56];
    unsigned long long duration;
};

struct nv_src {
    char pad[8];
    int state;
};

struct pos_info {
    char pad[44];
    unsigned long long len;
    char pad2[60 - 52];
    int uid;
};

struct track_info {
    char pad[20];
    char *next_path;
    char *bt_path;
    char pad2[48 - 28];
    unsigned track;
    char rest[64 - 52];
};

struct track_cfg {
    char pad[40];
    int format;
    unsigned flags;
    char rest[64 - 48];
};

struct nv_track {
    void *owner;
    struct nv_src *src;
    char pad0[112 - 8];
    struct nv_graph *graph;
    char pad1[0x7c - 116];
    struct pos_info pos;
    struct track_info a;
    struct track_cfg b;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char msg_prep[] __asm__("s_0829abb4");
extern const char fmt_bt_url[] __asm__("s_0829abc0");
extern const char fmt_source[] __asm__("s_0829abd4");
extern const char str_cdda[] __asm__("s_0829ac00");
extern const char str_file[] __asm__("s_0829ac08");
extern const char msg_cdda_open[] __asm__("s_0829ac10");
extern const char fmt_conf[] __asm__("s_0829ac28");
extern const char fmt_configuring[] __asm__("s_0829ac68");
extern const char str_cd0[] __asm__("s_082994bc");
extern const char msg_configured[] __asm__("s_0829aca0");
extern const char fmt_conf_failed[] __asm__("s_0829acac");
extern const char msg_file_open[] __asm__("s_0829acd8");
extern const char msg_duration[] __asm__("s_0829acf8");
extern const char msg_attached[] __asm__("s_0829ad0c");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int sprintf(char *s, const char *fmt, ...);
void free(void *p);
char *strdup(const char *s);
unsigned strlen(const char *s);
unsigned __stackavail(void);
int atoi(const char *s);
long a2dp_mono_ms(void);
unsigned wms_rate_gen(void);
int wms_rate_wait(unsigned gen, long deadline_ms);
void a2dp_prepare_log(int rate, long ms, int waits);
}
int wms_bt_rate(const char *url, int *mode) __asm__("FUN_0805e828");
int nv_set_format(int fmt, int a, int b) __asm__("FUN_080bc600");
void nv_cdda_lock(void) __asm__("FUN_08056144");
int nv_cdda_create(struct nv_cdda_src **sp) __asm__("FUN_0810d840");
int nv_file_create(struct nv_file_src **sp) __asm__("FUN_080ced40");
int nv_failed(int r) __asm__("FUN_0804f7ec");
char *nv_strrchr(char *s, int c) __asm__("FUN_08062de0");
const char *nv_error_string(unsigned hr) __asm__("FUN_080bbbc0");
unsigned vec_size(struct vec *v) __asm__("FUN_08062d28");
unsigned *vec_at(struct vec *v, unsigned i) __asm__("FUN_08062d6c");

int nv_track_prepare(struct nv_track *t, int x) __asm__("FUN_0805eaf8");
extern "C" int nv_raw_video_prepare(void *graph, const char *url, int fmt, unsigned long long *dur);
extern "C" int nv_video_prepare(void *graph, const char *url, int fmt, void *conf, unsigned long long *dur);

int nv_track_prepare(struct nv_track *t, int x)
{
    int hr;
    unsigned long long dur;
    nv_conf conf;
    char *url = 0;
    int fmt = t->b.format;
    int mode;
    int rate;
    long long unused;

    TRACE(0, fmt_s, msg_prep);
    conf.a = 0;
    conf.b = 0;
    conf.uid = t->pos.uid;
    if (t->src->state == 2) {
        long t0 = a2dp_mono_ms();
        long deadline = t0 + 15000;
        unsigned gen;
        int waits = 0;

        for (;;) {
            gen = wms_rate_gen();
            rate = wms_bt_rate(t->a.next_path, &mode);
            if (rate != 0 && rate != -1)
                break;
            if (wms_rate_wait(gen, deadline) == 260)
                break;
            waits++;
        }
        if (waits)
            a2dp_prepare_log(rate, a2dp_mono_ms() - t0, waits);
        if (rate <= 0)
            return 0x40001;
        free(t->a.bt_path);
        t->a.bt_path = strdup(t->a.next_path);
        url = (char *)alloca(__builtin_strlen(t->a.next_path) + 20);
        sprintf(url, fmt_bt_url, rate, mode == 3 ? "AAC" : bt_codecs[mode], t->a.next_path);
        t->b.format = 40;
        TRACE(0, fmt_s, url);
    }
    hr = nv_set_format(fmt, 4, 0);
    TRACE(0, fmt_source, (t->b.flags & 4) ? str_cdda : str_file);
    if (t->b.flags & 4) {
        nv_cdda_lock();
        hr = nv_cdda_create(&t->graph->cdda);
        if (nv_failed(hr))
            return 0x80002;
        TRACE(0, fmt_s, msg_cdda_open);
        hr = t->graph->cdda->open(t->graph);
        if (nv_failed(hr))
            return 0x10004;
        TRACE(0, fmt_conf, conf.uid, t);
        hr = t->graph->cdda->set_conf(&conf);
        TRACE(0, fmt_configuring, t->a.next_path, fmt);
        hr = t->graph->cdda->configure(str_cd0, atoi(nv_strrchr(t->a.next_path, 'k') + 1), 1);
        TRACE(0, fmt_s, msg_configured);
        if (nv_failed(hr)) {
            TRACE(0, fmt_conf_failed, nv_error_string(hr));
            return 0x10004;
        }
        hr = t->graph->cdda->get_toc(t->graph->toc);
        t->a.track = atoi(nv_strrchr(t->a.next_path, 'k') + 1);
        if (nv_failed(hr))
            return 0x40002;
        dur = t->a.track < vec_size(&t->graph->tracks) ? (unsigned long long)*vec_at(&t->graph->tracks, t->a.track) : 0;
    } else {
        if (!url && fmt == 38) {
            if (nv_raw_video_prepare(t->graph, t->a.next_path, fmt, &dur) != 0)
                return 0x10004;
            goto done;
        }
        if (!url && hr == 0 && nv_video_prepare(t->graph, t->a.next_path, fmt, &conf, &dur) == 0)
            goto done;
        hr = nv_file_create(&t->graph->audio);
        if (nv_failed(hr))
            return 0x80002;
        TRACE(0, fmt_s, msg_file_open);
        hr = t->graph->audio->open(t->graph);
        if (nv_failed(hr))
            return 0x10004;
        TRACE(0, fmt_conf, conf.uid, t);
        hr = t->graph->audio->set_conf(&conf);
        TRACE(0, fmt_configuring, url ? url : t->a.next_path, fmt);
        hr = t->graph->audio->configure(url ? url : t->a.next_path, fmt);
        TRACE(0, fmt_s, msg_configured);
        if (nv_failed(hr)) {
            TRACE(0, fmt_conf_failed, nv_error_string(hr));
            return 0x10004;
        }
        hr = t->graph->audio->get_duration(&t->graph->duration);
        if (nv_failed(hr))
            return 0x40002;
        dur = t->graph->duration;
    }
done:
    TRACE(0, fmt_s, msg_duration);
    t->pos.len = dur / 90;
    TRACE(0, fmt_s, msg_attached);
    return 0;
}

__asm__(".set _ZN7nv_confC1Ev, FUN_08063008");
