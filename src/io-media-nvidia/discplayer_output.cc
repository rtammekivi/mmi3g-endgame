/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: strdup=0x080458d0 stricmp=0x0804554c free=0x08045e64 memset=0x08045954 strnicmp=0x08045b70 strlen=0x08045d20 __stackavail=0x080453d8 strcpy=0x08044fb8 */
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
#define TRACE0(fmt) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self()); \
    else \
        DBG->verbose = DBG->verbose

struct graph_err {
    int code;
    int a;
    int b;
    int c;
};

struct nv_route {
    int x0;
    int channel;
};

struct nv_output {
    void *out;
    int x4;
    int x8;
    struct nv_output *next;
};

struct nv_io {
    int x0;
    int x4;
    struct nv_route *route;
    int xc;
    struct nv_output *outputs;
    int x14;
};
struct discplayer {
    int x0;
    int x4;
    unsigned flags;
    int xc;
    char mutex[8];
};

struct pml_event {
    char pad[0x10];
    int title;
};

struct iom_graph {
    int x0;
    int x4;
    unsigned long long track;
    void *owner;
    void *err_handle;
    char pad[0x44 - 0x18];
    struct discplayer *cl;
    char pad0[0x50 - 0x48];
    struct nv_io io;
    char pad1[0x78 - 0x68];
    int channel;
    unsigned state;
    int interval;
    char pad2[0x1a8 - 0x84];
    unsigned mode;
    char pad21[0x1b8 - 0x1ac];
    struct pml_event ev;
    char pad3[0x230 - 0x1cc];
    char *out_file;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char msg_cl_mutex[] __asm__("s_0829dc2c");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_one_encoder[] __asm__("s_0829eba4");
extern const char msg_attach_ripper[] __asm__("s_0829ebd4");
extern const char str_ripper[] __asm__("s_0829ec14");
extern const char str_sbc[] __asm__("s_0829ec28");
extern const char str_mp3[] __asm__("s_0829ec2c");
extern const char msg_set_to_rip[] __asm__("s_0829ec30");
extern const char msg_unknown_mime[] __asm__("s_0829ec64");
extern const char msg_bad_mime[] __asm__("s_0829ec80");
extern const char msg_attach_output_failed[] __asm__("s_0829ecb4");
extern const char msg_set_file_out[] __asm__("s_0829eccc");
extern char nvidia_mutex[] __asm__("d_082c41ec");
extern const char msg_nvidia_mutex[] __asm__("s_0829dbac");
extern const char msg_attach_url[] __asm__("s_0829ece4");
extern const char str_file_prefix[] __asm__("s_0829ed10");
extern const char msg_output_file[] __asm__("s_0829ed18");
extern const char msg_output_stripped[] __asm__("s_0829ed44");
extern const char msg_mime_set[] __asm__("s_0829ed74");
extern const char msg_attach_url_end[] __asm__("s_0829ed94");
extern const char msg_no_mime[] __asm__("s_0829edb0");
extern const char msg_lookup_result[] __asm__("s_0829ede8");
extern const char msg_no_channels[] __asm__("s_0829ee1c");
extern const char msg_no_entry[] __asm__("s_0829ee40");
extern const char msg_attach_url_failed[] __asm__("s_0829ee68");
extern const char msg_detach_output_in[] __asm__("s_0829ee8c");
extern const char msg_detach_output_out[] __asm__("s_0829eeac");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
char *strdup(const char *s);
int stricmp(const char *a, const char *b);
void free(void *p);
void *memset(void *d, int c, unsigned n);
int strnicmp(const char *a, const char *b, unsigned n);
unsigned strlen(const char *s);
unsigned __stackavail(void);
char *strcpy(char *d, const char *s);
}
void graph_error(void *h, struct graph_err *e, const char *msg, ...) __asm__("FUN_0807c5e0");
char *nv_strrchr(char *s, int c) __asm__("FUN_08062de0");
int nv_mixer_lookup(struct nv_io *io, const char *path, struct nv_route **e) __asm__("FUN_0804edd4");
void nv_io_release_input(struct nv_io *io) __asm__("FUN_0804f240");
void nv_mixer_update(void) __asm__("FUN_0804e950");
int nv_output_add(struct nv_io *io, const char *name, void **out) __asm__("FUN_0804cca8");
void nv_output_remove(struct nv_io *io, void *o) __asm__("FUN_0804cb68");
int nv_route_alloc(struct nv_io *io, struct nv_route **rt) __asm__("FUN_0804ef98");

int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int dp_seek_title(struct iom_graph *g, int title, unsigned long long pos) __asm__("FUN_08071e54");

int discplayer_set_interval(struct iom_graph *g, int v) __asm__("FUN_080711d8");
int discplayer_get_interval(struct iom_graph *g, int *v) __asm__("FUN_08071234");
int discplayer_seek(struct iom_graph *g, int x, int y, unsigned long long pos) __asm__("FUN_08071290");
int discplayer_attach_output(struct iom_graph *g, const char *file, const char *mime) __asm__("FUN_080712d4");
int discplayer_attach_output_url(struct iom_graph *g, const char *url, int *out) __asm__("FUN_08071640");
int discplayer_detach_output(struct iom_graph *g, void *out) __asm__("FUN_08071c14");

#define alloca(s) ((((s) + 3) & ~3) < __stackavail() ? __builtin_alloca(s) : 0)

int discplayer_set_interval(struct iom_graph *g, int v)
{
    struct discplayer *cl;

    cl = g->cl;
    dp_mutex_lock(cl->mutex, msg_cl_mutex, src_file, 2262);
    g->interval = v;
    dp_mutex_unlock(cl->mutex, msg_cl_mutex);
    return 0;
}

int discplayer_get_interval(struct iom_graph *g, int *v)
{
    struct discplayer *cl;

    cl = g->cl;
    dp_mutex_lock(cl->mutex, msg_cl_mutex, src_file, 2270);
    *v = g->interval;
    dp_mutex_unlock(cl->mutex, msg_cl_mutex);
    return 0;
}

int discplayer_seek(struct iom_graph *g, int x, int y, unsigned long long pos)
{
    int r;

    r = -1;
    if (g->ev.title)
        r = dp_seek_title(g, g->ev.title, pos);
    return r;
}

int discplayer_attach_output(struct iom_graph *g, const char *file, const char *mime)
{
    void *out;
    struct nv_route *rt;
    struct graph_err err;

    if (g->state & 0xc0000000) {
        err.code = 0x80002;
        graph_error(g->err_handle, &err, msg_one_encoder);
        return -1;
    }
    if ((g->out_file = strdup(file)) != 0) {
        TRACE0(msg_attach_ripper);
        if (nv_output_add(&g->io, str_ripper, &out) != -1) {
            if (g->io.route != 0 || nv_route_alloc(&g->io, &rt) == 0) {
                if (stricmp(mime, str_sbc) == 0)
                    g->state |= 0x80000000;
                else if (stricmp(mime, str_mp3) == 0)
                    g->state |= 0x40000000;
                if (g->state & 0xc0000000) {
                    g->channel = g->io.route->channel;
                    TRACE(msg_set_to_rip, g->channel);
                    return 0;
                }
                TRACE(fmt_line, msg_unknown_mime);
            }
            nv_output_remove(&g->io, out);
        }
        free(g->out_file);
        g->out_file = 0;
    }
    err.code = 0x10004;
    graph_error(g->err_handle, &err, msg_bad_mime);
    TRACE(fmt_line, msg_attach_output_failed);
    TRACE(fmt_line, msg_set_file_out);
    return -1;
}

int discplayer_attach_output_url(struct iom_graph *g, const char *url, int *out)
{
    struct nv_route *rt;
    void *output;
    char *path;
    struct graph_err err;
    int ret;
    char *mime;

    ret = 0;
    dp_mutex_lock(nvidia_mutex, msg_nvidia_mutex, src_file, 2332);
    memset(&err, 0, 16);
    TRACE(msg_attach_url, url);
    if (strnicmp(url, str_file_prefix, 5) == 0) {
        url += 5;
        TRACE(msg_output_file, url);
        while (*url && url[1] == '/')
            url++;
        TRACE(msg_output_stripped, url);
        path = (char *)alloca(__builtin_strlen(url) + 1);
        strcpy(path, url);
        mime = nv_strrchr(path, '?');
        if (mime && mime != path) {
            *mime++ = 0;
            TRACE(msg_mime_set, mime);
            ret = discplayer_attach_output(g, path, mime);
            dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
            TRACE(fmt_line, msg_attach_url_end);
            return ret;
        }
        err.code = 0x10003;
        graph_error(g->err_handle, &err, msg_no_mime);
    }
    if ((err.code = nv_mixer_lookup(&g->io, url, &rt)) == 0 || err.code == 0x80002) {
        g->io.route = rt;
        g->channel = rt->channel;
        TRACE(msg_lookup_result, g->channel);
        *out = 0;
        dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
        TRACE(fmt_line, msg_attach_url_end);
        return 0;
    }
    if ((*out = nv_output_add(&g->io, url, &output)) != -1) {
        if (g->io.route != 0 || nv_route_alloc(&g->io, &rt) == 0) {
            g->channel = g->io.route->channel;
            dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
            TRACE(fmt_line, msg_attach_url_end);
            return 0;
        }
        nv_output_remove(&g->io, output);
        graph_error(g->err_handle, &err, msg_no_channels);
    }
    graph_error(g->err_handle, &err, msg_no_entry, url);
    dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
    TRACE(fmt_line, msg_attach_url_failed);
    return ret;
}

int discplayer_detach_output(struct iom_graph *g, void *out)
{
    struct nv_output *cur;
    struct nv_output **pp;
    int found;

    TRACE(fmt_line, msg_detach_output_in);
    dp_mutex_lock(nvidia_mutex, msg_nvidia_mutex, src_file, 2389);
    pp = &g->io.outputs;
    found = 0;
    if (out == 0) {
        nv_io_release_input(&g->io);
        found = 1;
    } else {
        while ((cur = *pp) != 0) {
            if (cur->out == out) {
                *pp = cur->next;
                free(cur);
                found = 1;
            } else
                pp = &cur->next;
        }
    }
    if (found && g->mode > 1)
        nv_mixer_update();
    dp_mutex_unlock(nvidia_mutex, msg_nvidia_mutex);
    TRACE(fmt_line, msg_detach_output_out);
    return 0;
}
