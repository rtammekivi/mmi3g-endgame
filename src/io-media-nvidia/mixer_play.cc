/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x08380798)

struct mixer_channel;

struct mixer_output {
    int id;
    int x4;
    struct mixer_channel *ch;
    struct mixer_output *next;
};

struct mixer_io {
    int x0;
    int x4;
    struct mixer_channel *in;
    int x0c;
    struct mixer_output *outputs;
    int enabled;
};

struct maudio_encoder {
    virtual ~maudio_encoder();
};

struct mixer_graph {
    void *owner;
    void *cls;
    void *x8;
    int state;
    struct mixer_io io;
    maudio_encoder *enc;
    int id;
    char pad[0x48 - 0x30];
    char *dev;
    unsigned flags;
};

struct nv_engine {
    virtual void init();
    virtual void shutdown();
    virtual int get_volume(float *v);
    virtual int set_volume(float v);
};

extern const char fmt_s[] __asm__("s_08296e94");
extern const char src_file[] __asm__("s_08296ed4");
extern const char s_nvidia_mutex[] __asm__("s_0829728c");
extern const char str_mixer_prefix[] __asm__("s_082976c8");
extern const char msg_play[] __asm__("s_08297b5c");
extern const char msg_play_no_input[] __asm__("s_08297b6c");
extern const char msg_play_end[] __asm__("s_08297b94");
extern const char msg_stop[] __asm__("s_08297ba4");
extern const char msg_stop_end[] __asm__("s_08297bb4");
extern const char msg_remove_output[] __asm__("s_08297bc4");
extern const char msg_remove_output_end[] __asm__("s_08297bdc");
extern const char msg_remove_output_none[] __asm__("s_08297bf8");
extern const char msg_set_input[] __asm__("s_08297c1c");
extern const char msg_set_input_name[] __asm__("s_08297c30");
extern const char msg_set_input_bad[] __asm__("s_08297c68");
extern const char msg_set_input_end[] __asm__("s_08297c9c");
extern const char msg_set_volume[] __asm__("s_08297cb4");
extern const char msg_set_volume_end[] __asm__("s_08297cc8");
extern const char msg_get_volume[] __asm__("s_08297cdc");
extern const char msg_get_volume_end[] __asm__("s_08297cf0");
extern struct mixer_channel input_channels[] __asm__("d_082c42d0");
extern char nvidia_mutex[] __asm__("d_082c41ec");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void free(void *p);
}
int mutex_lock_dbg(void *m, const char *name, const char *file, int line) __asm__("FUN_0804f3c0");
int mutex_unlock_dbg(void *m, const char *name) __asm__("FUN_0804f4e0");
void mixer_dsp_gate_open(void) __asm__("FUN_0804a840");
void mixer_dsp_gate_close(void) __asm__("FUN_0804a978");
void nv_io_enable(struct mixer_io *io, int update) __asm__("FUN_0804c6f8");
int nv_mixer_update(void) __asm__("FUN_0804e950");
void encoder_stop(maudio_encoder *e) __asm__("FUN_0804b79c");
struct mixer_channel *mixer_find_channel(const char *name, struct mixer_channel *tab, int n) __asm__("FUN_0804c424");
nv_engine *nv_engine_get(void) __asm__("FUN_080a3400");
int nv_result(int r) __asm__("FUN_0804b92c");

int mixer_play(struct mixer_graph *g) __asm__("FUN_0804dfa0");
int mixer_stop(struct mixer_graph *g) __asm__("FUN_0804e130");
int mixer_remove_output(struct mixer_graph *g, int id) __asm__("FUN_0804e2a0");
int mixer_set_input(struct mixer_graph *g, const char *name) __asm__("FUN_0804e474");
int mixer_set_volume(struct mixer_graph *g, int x, const unsigned char *vol) __asm__("FUN_0804e680");
int mixer_get_volume(struct mixer_graph *g, int x, unsigned char *vol) __asm__("FUN_0804e7f0");

int mixer_play(struct mixer_graph *g)
{
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_play);
    else
        DBG->verbose = DBG->verbose;
    if (g->io.in == 0) {
        if (DBG->verbose > 0)
            printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_play_no_input);
        else
            DBG->verbose = DBG->verbose;
        return -1;
    }
    mixer_dsp_gate_open();
    mutex_lock_dbg(nvidia_mutex, s_nvidia_mutex, src_file, 783);
    g->io.enabled = 0;
    nv_io_enable(&g->io, 1);
    g->state = 4;
    mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
    mixer_dsp_gate_close();
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_play_end);
    else
        DBG->verbose = DBG->verbose;
    return 0;
}

int mixer_stop(struct mixer_graph *g)
{
    int r;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_stop);
    else
        DBG->verbose = DBG->verbose;
    mixer_dsp_gate_open();
    mutex_lock_dbg(nvidia_mutex, s_nvidia_mutex, src_file, 797);
    g->state = 1;
    g->io.enabled = 0;
    r = nv_mixer_update();
    if (g->flags & 0x60) {
        encoder_stop(g->enc);
        delete g->enc;
        g->enc = 0;
    }
    mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
    mixer_dsp_gate_close();
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_stop_end);
    else
        DBG->verbose = DBG->verbose;
    return r;
}

int mixer_remove_output(struct mixer_graph *g, int id)
{
    struct mixer_output *cur;
    struct mixer_output **pp = &g->io.outputs;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_remove_output);
    else
        DBG->verbose = DBG->verbose;
    mutex_lock_dbg(nvidia_mutex, s_nvidia_mutex, src_file, 815);
    for (cur = g->io.outputs; cur != 0; cur = cur->next) {
        if (cur->id == id) {
            *pp = cur->next;
            free(cur);
            mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
            if (g->state == 4)
                nv_mixer_update();
            if (g->io.outputs == 0)
                g->io.enabled = 0;
            if (DBG->verbose > 0)
                printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_remove_output_end);
            else
                DBG->verbose = DBG->verbose;
            return 0;
        }
        pp = &cur->next;
    }
    mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_remove_output_none);
    else
        DBG->verbose = DBG->verbose;
    return 2;
}

int mixer_set_input(struct mixer_graph *g, const char *name)
{
    struct mixer_channel *ch;
    int x;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_set_input);
    else
        DBG->verbose = DBG->verbose;
    if (DBG->verbose > 0)
        printf(msg_set_input_name, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), name);
    else
        DBG->verbose = DBG->verbose;
    if (__builtin_strncmp(name, str_mixer_prefix, 6) == 0)
        name += 6;
    ch = mixer_find_channel(name, input_channels, 7);
    if (ch != 0) {
        x = g->io.x0c;
        g->io.in = ch;
        g->io.x0c = x;
    } else {
        if (DBG->verbose > 0)
            printf(msg_set_input_bad, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), name);
        else
            DBG->verbose = DBG->verbose;
        if (DBG->verbose > 0)
            printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_set_input_end);
        else
            DBG->verbose = DBG->verbose;
        return 2;
    }
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_set_input_end);
    else
        DBG->verbose = DBG->verbose;
    return 0;
}

int mixer_set_volume(struct mixer_graph *g, int x, const unsigned char *vol)
{
    int r;
    float v = *vol / 100.0;
    nv_engine *e;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_set_volume);
    else
        DBG->verbose = DBG->verbose;
    mixer_dsp_gate_open();
    mutex_lock_dbg(nvidia_mutex, s_nvidia_mutex, src_file, 861);
    e = nv_engine_get();
    r = e->set_volume(v);
    mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
    mixer_dsp_gate_close();
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_set_volume_end);
    else
        DBG->verbose = DBG->verbose;
    return nv_result(r);
}

int mixer_get_volume(struct mixer_graph *g, int x, unsigned char *vol)
{
    int r;
    float v;
    nv_engine *e;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_get_volume);
    else
        DBG->verbose = DBG->verbose;
    mutex_lock_dbg(nvidia_mutex, s_nvidia_mutex, src_file, 874);
    e = nv_engine_get();
    r = e->get_volume(&v);
    *vol = v * 100.0f;
    mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_get_volume_end);
    else
        DBG->verbose = DBG->verbose;
    return nv_result(r);
}
