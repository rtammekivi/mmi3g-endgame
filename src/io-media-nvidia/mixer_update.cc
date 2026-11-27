/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct io_node;

struct dbg {
    char pad[0x34];
    struct io_node *iolist;
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define NV ((struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x08380798)

struct chan_state {
    unsigned short x0;
    unsigned short flags;
};

struct mixer_channel {
    const char *name;
    int id;
    int x8;
    struct chan_state st;
    int x10;
};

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

struct io_node {
    struct mixer_io *io;
    struct io_node *next;
};

struct route {
    int id;
    int busy;
    int input;
};

struct nv_engine {
    virtual void init();
    virtual void shutdown();
    virtual int get_volume(float *v);
    virtual int set_volume(float v);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void connect(int out, int flag);
    virtual int apply(struct route *r, int n);
};

extern const char fmt_s[] __asm__("s_08296e94");
extern const char src_file[] __asm__("s_08296ed4");
extern const char s_nvidia_mutex[] __asm__("s_0829728c");
extern const char str_mixer_prefix[] __asm__("s_082976c8");
extern const char msg_update[] __asm__("s_08297d04");
extern const char msg_update_routes[] __asm__("s_08297d18");
extern const char msg_route_used[] __asm__("s_08297d2c");
extern const char msg_routes[] __asm__("s_08297d6c");
extern const char msg_route_line[] __asm__("s_08297d84");
extern const char str_busy[] __asm__("s_08297db8");
extern const char str_free[] __asm__("s_08297dc0");
extern const char msg_apply_failed[] __asm__("s_08297dcc");
extern const char msg_update_end[] __asm__("s_08297dfc");
extern const char msg_attach_input[] __asm__("s_08297e10");
extern const char msg_attach_input_end[] __asm__("s_08297e2c");
extern const char msg_route_alloc[] __asm__("s_08297e48");
extern const char msg_route_alloc_id[] __asm__("s_08297e60");
extern const char msg_route_alloc_end[] __asm__("s_08297e84");
extern const char msg_route_alloc_none[] __asm__("s_08297e9c");
extern struct mixer_channel input_channels[] __asm__("d_082c42d0");
extern struct route nv_routes[5] __asm__("d_083806f8");
extern char nvidia_mutex[] __asm__("d_082c41ec");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
}
int mutex_lock_dbg(void *m, const char *name, const char *file, int line) __asm__("FUN_0804f3c0");
int mutex_unlock_dbg(void *m, const char *name) __asm__("FUN_0804f4e0");
void nv_route_init(void) __asm__("FUN_0804cfac");
nv_engine *nv_engine_get(void) __asm__("FUN_080a3400");
int nv_failed(int r) __asm__("FUN_0804f7ec");
int nv_result(int r) __asm__("FUN_0804b92c");
const char *nv_strerror(int r) __asm__("FUN_080bbbc0");
struct mixer_channel *mixer_find_channel(const char *name, struct mixer_channel *tab, int n) __asm__("FUN_0804c424");
void nv_io_release_input(struct mixer_io *io) __asm__("FUN_0804f240");

int nv_mixer_update(void) __asm__("FUN_0804e950");
int mixer_attach_input(struct mixer_io *io, const char *name, struct mixer_channel **out) __asm__("FUN_0804edd4");
int nv_route_alloc(struct mixer_io *io, struct mixer_channel **out) __asm__("FUN_0804ef98");

int nv_mixer_update(void)
{
    nv_engine *e = nv_engine_get();
    int i = 0;
    struct mixer_output *out;
    int r;
    struct io_node *n;
    int idx;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_update);
    else
        DBG->verbose = DBG->verbose;
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_update_routes);
    else
        DBG->verbose = DBG->verbose;
    mutex_lock_dbg(nvidia_mutex, s_nvidia_mutex, src_file, 896);
    nv_route_init();
    for (n = NV->iolist; n != 0; n = n->next) {
        if (n->io->enabled) {
            for (out = n->io->outputs; out != 0; out = out->next, i++) {
                if ((idx = out->ch->id - 1) <= 3 && nv_routes[idx].busy == 0 &&
                    (!(n->io->in->st.flags & 2) || (out->ch->st.flags & 4))) {
                    nv_routes[idx].busy = 1;
                    if (DBG->verbose > 0)
                        printf(msg_route_used, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), idx, idx);
                    else
                        DBG->verbose = DBG->verbose;
                    nv_routes[idx].input = n->io->in->id;
                    e->connect(out->ch->id, (out->ch->st.flags & 4) != 0);
                }
            }
        }
    }
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_routes);
    else
        DBG->verbose = DBG->verbose;
    for (i = 0; i <= 4; i++) {
        if (DBG->verbose > 0)
            printf(msg_route_line, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), i, nv_routes[i].input,
                   nv_routes[i].busy ? str_busy : str_free, nv_routes[i].id);
        else
            DBG->verbose = DBG->verbose;
    }
    r = e->apply(nv_routes, 5);
    if (nv_failed(r)) {
        if (DBG->verbose > 0)
            printf(msg_apply_failed, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), r, nv_strerror(r));
        else
            DBG->verbose = DBG->verbose;
    }
    mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_update_end);
    else
        DBG->verbose = DBG->verbose;
    return nv_result(r);
}

int mixer_attach_input(struct mixer_io *io, const char *name, struct mixer_channel **out)
{
    struct mixer_channel *ch;
    int r = 0;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_attach_input);
    else
        DBG->verbose = DBG->verbose;
    if (__builtin_strncmp(name, str_mixer_prefix, 6) == 0)
        name += 6;
    while (*name == '/')
        name++;
    ch = mixer_find_channel(name, input_channels, 7);
    if (ch != 0) {
        if (out)
            *out = ch;
        mutex_lock_dbg(nvidia_mutex, s_nvidia_mutex, src_file, 945);
        if (!(ch->st.flags & 0x20)) {
            if (io->in)
                nv_io_release_input(io);
            ch->st.flags |= 0x20;
            io->in = ch;
        } else
            r = 0x80002;
        mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
    } else
        r = 0x10001;
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_attach_input_end);
    else
        DBG->verbose = DBG->verbose;
    return r;
}

int nv_route_alloc(struct mixer_io *io, struct mixer_channel **out)
{
    int i;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_route_alloc);
    else
        DBG->verbose = DBG->verbose;
    mutex_lock_dbg(nvidia_mutex, s_nvidia_mutex, src_file, 965);
    for (i = 7; i > 3; i--) {
        if (!(input_channels[i - 1].st.flags & 0x20)) {
            input_channels[i - 1].st.flags |= 0x20;
            *out = io->in = &input_channels[i - 1];
            mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
            if (DBG->verbose > 0)
                printf(msg_route_alloc_id, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), io->in->id);
            else
                DBG->verbose = DBG->verbose;
            if (DBG->verbose > 0)
                printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_route_alloc_end);
            else
                DBG->verbose = DBG->verbose;
            return 0;
        }
    }
    mutex_unlock_dbg(nvidia_mutex, s_nvidia_mutex);
    if (DBG->verbose > 0)
        printf(msg_route_alloc_none, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), io->in->id);
    else
        DBG->verbose = DBG->verbose;
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_route_alloc_end);
    else
        DBG->verbose = DBG->verbose;
    return 0x80002;
}
