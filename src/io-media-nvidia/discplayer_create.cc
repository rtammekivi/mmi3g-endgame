/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: calloc=0x08045510 pthread_mutex_init=0x08045d14 free=0x08045e64 puts=0x080452ac strdup=0x080458d0 pthread_cond_init=0x0804581c pthread_join=0x08045dc8 pthread_cond_destroy=0x08045cb4 strnicmp=0x08045b70 strtoul=0x08045378 devctl=0x08045690 open=0x08045d38 close=0x08045e10 memset=0x08045954 pthread_mutex_destroy=0x08045c3c __get_errno_ptr=0x08045684 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct discplayer {
    int x0;
    int x4;
    unsigned flags;
    int xc;
    char mutex[8];
};

struct graph_err {
    int code;
    int a;
    int b;
    int c;
};

struct iom_graph {
    int x0;
    int x4;
    unsigned long long track;
    void *owner;
    void *err_handle;
    char gr_mutex[8];
    char event_mutex[8];
    char stop_mutex[8];
    int x30;
    int x34;
    int play_thread;
    char cond[8];
    struct discplayer *cl;
    char *name;
    int x4c;
    char io[0x68 - 0x50];
    int volume;
    int x6c;
    int x70;
    int x74;
    int x78;
    unsigned state;
    int x80;
    char clock[0xd0 - 0x84];
    int title;
    int chapter;
    char pad01[0xf0 - 0xd8];
    void *xf0;
    char pad00[0x19c - 0xf4];
    unsigned char x19c;
    char x19d;
    char x19e;
    unsigned char x19f;
    char pad1[0x1ac - 0x1a0];
    int speed;
    char pad2[0x1b8 - 0x1b0];
    char ev[0x2c];
    int sp;
    char pad3[0x224 - 0x1e8];
    int x224;
    int id;
    char pad4[0x250 - 0x22c];
    int x250;
    char pad5[600 - 0x254];
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern char nvidia_mutex[] __asm__("d_082c41ec");
extern const char msg_nvidia_mutex[] __asm__("s_0829dbac");
extern const char msg_init_in[] __asm__("s_0829dbbc");
extern const char msg_init_out[] __asm__("s_0829dbd0");
extern const char msg_init_failed[] __asm__("s_0829dbe8");
extern const char msg_dvdnavigator_init[] __asm__("s_0829dc04");
extern const char msg_dvdtrackplayer_init[] __asm__("s_0829dc18");
extern const char msg_cl_mutex[] __asm__("s_0829dc2c");
extern const char msg_cleanup_early[] __asm__("s_0829dc38");
extern const char msg_cleanup_in[] __asm__("s_0829dc88");
extern const char msg_cleanup_out[] __asm__("s_0829dca0");
extern const char msg_create_in[] __asm__("s_0829dcb8");
extern const char msg_graph_type[] __asm__("s_0829dcd0");
extern const char str_dvdtrackplayer[] __asm__("s_0829dcf4");
extern const char str_discplayer[] __asm__("s_0829dd04");
extern const char str_dvdnavigator[] __asm__("s_0829dd10");
extern const char str_empty[] __asm__("s_0829c428");
extern const char msg_player_created[] __asm__("s_0829dd20");
extern const char msg_fail_cond[] __asm__("s_0829dd40");
extern const char msg_fail_event[] __asm__("s_0829dd48");
extern const char msg_fail_gr[] __asm__("s_0829dd50");
extern const char msg_fail_stop[] __asm__("s_0829dd54");
extern const char msg_fail_io[] __asm__("s_0829dd5c");
extern const char msg_create_out[] __asm__("s_0829dd64");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_destroy_in[] __asm__("s_0829dd7c");
extern const char msg_join_stopper[] __asm__("s_0829ddd0");
extern const char msg_join_trackplayer[] __asm__("s_0829ddf4");
extern const char msg_destroy_out[] __asm__("s_0829de2c");
extern const char msg_attach_in[] __asm__("s_0829de44");
extern const char str_dvd_prefix[] __asm__("s_0829de60");
extern const char msg_mme_chapter[] __asm__("s_0829de68");
extern const char msg_trackplayer_pos[] __asm__("s_0829de9c");
extern const char msg_changing_device[] __asm__("s_0829ded4");
extern const char msg_attach_open[] __asm__("s_0829defc");
extern const char msg_attach_close[] __asm__("s_0829df34");
extern const char msg_region_failed[] __asm__("s_0829df6c");
extern const char msg_playing_from[] __asm__("s_0829dfb8");
extern const char msg_bad_url[] __asm__("s_0829dfd8");
extern const char msg_attach_out[] __asm__("s_0829e010");
extern const char msg_detach_in[] __asm__("s_0829e030");
extern const char msg_detach_out[] __asm__("s_0829e04c");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *calloc(unsigned n, unsigned size);
void free(void *p);
int pthread_mutex_init(void *m, const void *attr);
int pthread_mutex_destroy(void *m);
int puts(const char *s);
char *strdup(const char *s);
int pthread_cond_init(void *c, const void *attr);
void *memset(void *d, int c, unsigned n);
int pthread_join(int t, void **ret);
int pthread_cond_destroy(void *c);
int strnicmp(const char *a, const char *b, unsigned n);
unsigned long strtoul(const char *s, char **end, int base);
int devctl(int fd, int cmd, void *data, unsigned n, int *info);
int open(const char *path, int flags, ...);
int close(int fd);
int strcmp(const char *a, const char *b);
int *__get_errno_ptr(void) __attribute__((__const__));
}
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
void nv_global_init(void) __asm__("FUN_08057bc4");
void nv_global_fini(void) __asm__("FUN_08057bc0");
int nv_io_register(void *io, int flag) __asm__("FUN_0804c4fc");
void nv_io_release_input(void *io) __asm__("FUN_0804f240");
void nv_io_deregister(void *io) __asm__("FUN_0804ca04");
char *nv_strrchr(char *s, int c) __asm__("FUN_08062de0");
int dp_region_check(struct iom_graph *g, const char *dev) __asm__("FUN_080743b0");
void graph_error(void *h, struct graph_err *e, const char *msg) __asm__("FUN_0807c5e0");
int nv_io_busy(void *p) __asm__("FUN_0807774c");

struct discplayer *discplayer_init(void *arg) __asm__("FUN_0806acec");
struct discplayer *dvdnavigator_init(void *arg) __asm__("FUN_0806aee0");
struct discplayer *dvdtrackplayer_init(void *arg) __asm__("FUN_0806af80");
void discplayer_cleanup(struct discplayer *cl) __asm__("FUN_0806b020");
struct iom_graph *discplayer_create(struct discplayer *cl, void *owner, int x) __asm__("FUN_0806b18c");
void dp_shutdown(struct iom_graph *g, int x) __asm__("FUN_0806d8f8");
void discplayer_destroy(struct iom_graph *g) __asm__("FUN_0806b68c");
int discplayer_attach_input(struct iom_graph *g, const char *url, unsigned long long track) __asm__("FUN_0806b96c");
int discplayer_detach_input(struct iom_graph *g) __asm__("FUN_0806bed8");

#define errno (*__get_errno_ptr())

struct discplayer *discplayer_init(void *arg)
{
    struct discplayer *p;
    int r;

    dp_mutex_lock(nvidia_mutex, msg_nvidia_mutex, src_file, 1345);
    TRACE(fmt_line, msg_init_in);
    nv_global_init();
    p = (struct discplayer *)calloc(1, 24);
    if (p) {
        r = pthread_mutex_init(p->mutex, 0);
        if (r == 0) {
            p->x0 = p->x4 = 0;
            TRACE(fmt_line, msg_init_out);
            dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
            return p;
        }
        free(p);
        errno = r;
    }
    dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
    TRACE(fmt_line, msg_init_failed);
    return 0;
}

struct discplayer *dvdnavigator_init(void *arg)
{
    struct discplayer *p;

    p = discplayer_init(arg);
    TRACE(fmt_line, msg_dvdnavigator_init);
    if (p)
        p->flags |= 4;
    return p;
}

struct discplayer *dvdtrackplayer_init(void *arg)
{
    struct discplayer *p;

    p = discplayer_init(arg);
    TRACE(fmt_line, msg_dvdtrackplayer_init);
    if (p)
        p->flags |= 2;
    return p;
}

void discplayer_cleanup(struct discplayer *cl)
{
    dp_mutex_lock(cl->mutex, msg_cl_mutex, src_file, 1380);
    if (cl->x4)
        puts(msg_cleanup_early);
    TRACE(fmt_line, msg_cleanup_in);
    dp_mutex_lock(nvidia_mutex, msg_nvidia_mutex, src_file, 1384);
    nv_global_fini();
    dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
    dp_mutex_unlock(cl->mutex, msg_cl_mutex);
    pthread_mutex_destroy(cl->mutex);
    TRACE(fmt_line, msg_cleanup_out);
    free(cl);
}

struct iom_graph *discplayer_create(struct discplayer *cl, void *owner, int x)
{
    struct iom_graph *g;

    TRACE(fmt_line, msg_create_in);
    TRACE(msg_graph_type, (cl->flags & 4) ? str_dvdnavigator : (cl->flags & 2) ? str_dvdtrackplayer : str_discplayer);
    g = (struct iom_graph *)calloc(1, 600);
    if (g) {
        g->owner = owner;
        g->cl = cl;
        g->err_handle = (void *)x;
        g->x250 = 3;
        g->play_thread = -1;
        g->x30 = -1;
        g->x34 = -1;
        g->state = 0x200;
        g->x224 = 1;
        if (nv_io_register(g->io, 1) != -1) {
            if (pthread_mutex_init(g->stop_mutex, 0) == 0) {
                if (pthread_mutex_init(g->gr_mutex, 0) == 0) {
                    if (pthread_mutex_init(g->event_mutex, 0) == 0) {
                        if (pthread_cond_init(g->cond, 0) == 0) {
                            g->speed = 1000;
                            g->volume = 100;
                            g->x6c = 0;
                            g->x19c = 100;
                            g->x19f = 0;
                            g->x70 = 0;
                            g->x74 = 0;
                            g->name = strdup(str_empty);
                            memset(g->ev, 255, 12);
                            g->sp = 255;
                            dp_mutex_lock(cl->mutex, msg_cl_mutex, src_file, 1435);
                            g->id = ++cl->x0;
                            cl->x4++;
                            dp_mutex_unlock(cl->mutex, msg_cl_mutex);
                            TRACE(fmt_line, msg_player_created);
                            return g;
                        }
                        TRACE(fmt_line, msg_fail_cond);
                        pthread_mutex_destroy(g->event_mutex);
                    }
                    TRACE(fmt_line, msg_fail_event);
                    pthread_mutex_destroy(g->gr_mutex);
                }
                TRACE(fmt_line, msg_fail_gr);
                pthread_mutex_destroy(g->stop_mutex);
            }
            TRACE(fmt_line, msg_fail_stop);
        }
        TRACE(fmt_line, msg_fail_io);
        free(g);
    }
    puts(msg_create_out);
    return 0;
}

void discplayer_destroy(struct iom_graph *g)
{
    struct discplayer *cl;

    cl = g->cl;
    TRACE(msg_destroy_in, g->id);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 1464);
    if (g->xf0) {
        free(g->xf0);
        g->xf0 = 0;
    }
    dp_shutdown(g, 1);
    nv_io_release_input(g->io);
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    TRACE(msg_join_stopper, g->x34);
    pthread_join(g->x34, 0);
    TRACE(msg_join_trackplayer, g->play_thread);
    pthread_join(g->play_thread, 0);
    pthread_join(g->x30, 0);
    nv_io_deregister(g->io);
    dp_mutex_lock(cl->mutex, msg_cl_mutex, src_file, 1495);
    cl->x4--;
    dp_mutex_unlock(cl->mutex, msg_cl_mutex);
    pthread_mutex_destroy(g->gr_mutex);
    pthread_mutex_destroy(g->stop_mutex);
    pthread_mutex_destroy(g->event_mutex);
    pthread_cond_destroy(g->cond);
    free(g->name);
    free(g);
    TRACE(fmt_line, msg_destroy_out);
}

int discplayer_attach_input(struct iom_graph *g, const char *url, unsigned long long track)
{
    char *dev;
    char *p;
    struct graph_err err;
    int fd;
    char buf[256];

    dev = 0;
    memset(&err, 0, 16);
    TRACE(fmt_line, msg_attach_in);
    g->state &= ~4;
    if (strnicmp(url, str_dvd_prefix, 4) == 0) {
        TRACE(msg_mme_chapter, url);
        dev = strdup(url + 4);
        if (dev && (p = nv_strrchr(dev, '/'))) {
            *p = 0;
            g->chapter = strtoul(p + 1, 0, 10);
            if ((p = nv_strrchr(dev, '/'))) {
                *p = 0;
                g->title = strtoul(p + 1, 0, 10);
                TRACE(msg_trackplayer_pos, g->title, g->chapter);
                if (g->name == 0 || __builtin_strcmp(g->name, dev) != 0) {
                    TRACE(msg_changing_device, dev);
                    free(g->name);
                    fd = open(dev, 0);
                    if (fd > -1) {
                        TRACE(msg_attach_open, fd);
                        devctl(fd, 0x41000210, buf, 256, 0);
                        close(fd);
                        TRACE(msg_attach_close, fd);
                        free(dev);
                        dev = strdup(buf);
                    }
                    g->name = dev;
                    if (dp_region_check(g, g->name))
                        TRACE(fmt_line, msg_region_failed);
                    g->track = track;
                    TRACE(msg_playing_from, g->name);
                    return 0;
                }
                free(dev);
                return 0;
            }
        }
        free(dev);
    }
    err.code = 0x20001;
    graph_error(g->err_handle, &err, msg_bad_url);
    TRACE(fmt_line, msg_attach_out);
    return -1;
}

int discplayer_detach_input(struct iom_graph *g)
{
    struct graph_err err;

    TRACE(fmt_line, msg_detach_in);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 1562);
    if (nv_io_busy(g->clock) != 0 || !(g->state & 0x20)) {
        memset(&err, 0, 16);
        err.code = 0x20002;
        graph_error(g->err_handle, &err, msg_bad_url);
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
        return -1;
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    TRACE(fmt_line, msg_detach_out);
    return 0;
}
