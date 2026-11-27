/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: malloc=0x08045300 calloc=0x08045510 free=0x08045e64 memcpy=0x0804524c memset=0x08045954 pthread_join=0x08045dc8 pthread_create=0x08045090 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACEL(level, fmt, ...) \
    if (DBG->verbose > level) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct graph_err {
    int code;
    int a;
    int b;
    int c;
};

struct dp_sprms {
    int v[20];
};

struct dp_video {
    int width;
    int height;
    short aspect_x;
    short aspect_y;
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
    char pad[0x84 - 0x3c];
    char clock[0x1b8 - 0x84];
    struct dp_sprms sprms;
    char pad1[0x210 - 0x208];
    struct dp_video video;
    int x21c;
    int x220;
    unsigned video_flags;
};

struct dp_video_info {
    short aspect_x;
    short aspect_y;
    int width;
    int height;
    int xc;
    int screen_w;
    int screen_h;
    int x18;
    int x1c;
    int mode;
};

struct video_window {
    unsigned flags;
    unsigned src_x;
    unsigned src_y;
    unsigned src_w;
    unsigned src_h;
    int dst_x;
    int dst_y;
    int dst_w;
    int dst_h;
};

struct render_mgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual int set_zoom_rect(int autoscale, int sx, int sy, int sw, int sh, int dx, int dy, int dw, int dh);
};

struct dp_restore {
    struct iom_graph *g;
    void *data;
    int len;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_sprms_not_playing[] __asm__("s_0829f77c");
extern const char msg_no_memory[] __asm__("s_0829f928");
extern const char msg_bad_restore_size[] __asm__("s_0829f934");
extern const char msg_dvd_status[] __asm__("s_0829f954");
extern const char msg_video_status[] __asm__("s_0829f978");
extern const char msg_set_video[] __asm__("s_0829f99c");
extern const char msg_set_video_not_playing[] __asm__("s_0829f9bc");
extern const char fmt_set_video_rects[] __asm__("s_0829f9e4");
extern const char msg_set_zoom_failed[] __asm__("s_0829fa38");
extern const char msg_video_info[] __asm__("s_0829fa68");
extern const char msg_not_playing[] __asm__("s_0829fa78");
extern const char msg_video_info_failed[] __asm__("s_0829fa84");
extern const char fmt_nav_created[] __asm__("s_0829faa8");
extern struct render_mgr *render_mgr __asm__("d_083806f4");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *malloc(unsigned n);
void *calloc(unsigned n, unsigned size);
void free(void *p);
void *memcpy(void *d, const void *s, unsigned n);
void *memset(void *d, int c, unsigned n);
int pthread_join(int t, void **r);
int pthread_create(int *t, void *attr, void *(*fn)(void *), void *arg);
}
void graph_error(void *h, struct graph_err *e, const char *msg, ...) __asm__("FUN_0807c5e0");
int nv_io_busy(void *p) __asm__("FUN_0807774c");
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
void *dp_restore_thread(void *arg) __asm__("FUN_08075330");
int nv_failed(int hr) __asm__("FUN_0804f7ec");

int discplayer_restore(struct iom_graph *g, void *data, int len) __asm__("FUN_08075f5c");
int discplayer_get_sprms(struct iom_graph *g, struct dp_sprms *s) __asm__("FUN_080760e4");
int discplayer_get_video_status(struct iom_graph *g, struct dp_video *v) __asm__("FUN_0807622c");
int discplayer_set_video_properties(struct iom_graph *g, struct video_window *w) __asm__("FUN_08076358");
int discplayer_get_video_info(struct iom_graph *g, struct dp_video_info *vi) __asm__("FUN_080765f4");
int discplayer_get_one(void *x, int *v) __asm__("FUN_080767e4");
void *discplayer_nav_create(void *x) __asm__("FUN_080767f8");
void discplayer_nav_destroy(void *p) __asm__("FUN_08076884");

int discplayer_restore(struct iom_graph *g, void *data, int len)
{
    struct dp_restore *req;
    struct graph_err err;

    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 3083);
    if (len == 96) {
        req = (struct dp_restore *)malloc(12);
        if (req) {
            req->g = g;
            if ((req->data = malloc(len)) != 0) {
                memcpy(req->data, data, req->len = len);
                if (g->play_thread != -1) {
                    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
                    pthread_join(g->play_thread, 0);
                    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 3092);
                }
                pthread_create(&g->play_thread, 0, dp_restore_thread, req);
                return 0;
            }
            free(req);
        }
        err.code = 0x80002;
        graph_error(g->err_handle, &err, msg_no_memory);
    } else {
        free(req->data);
        free(req);
        err.code = 0x20001;
        graph_error(g->err_handle, &err, msg_bad_restore_size);
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return -1;
}

int discplayer_get_sprms(struct iom_graph *g, struct dp_sprms *s)
{
    struct graph_err err;

    TRACEL(4, fmt_line, msg_dvd_status);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 3113);
    if (nv_io_busy(g->clock)) {
        *s = g->sprms;
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
        return 0;
    }
    memset(&err, 0, 16);
    err.code = 0x20002;
    graph_error(g->err_handle, &err, msg_sprms_not_playing);
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return -1;
}

int discplayer_get_video_status(struct iom_graph *g, struct dp_video *v)
{
    struct graph_err err;

    TRACEL(0, fmt_line, msg_video_status);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 3129);
    if (nv_io_busy(g->clock))
        *v = g->video;
    else {
        memset(&err, 0, 16);
        err.code = 0x20002;
        graph_error(g->err_handle, &err, msg_sprms_not_playing);
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return 0;
}

int discplayer_set_video_properties(struct iom_graph *g, struct video_window *w)
{
    int hr;
    struct graph_err err;

    TRACEL(0, fmt_line, msg_set_video);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 3145);
    if (!nv_io_busy(g->clock)) {
        memset(&err, 0, 16);
        err.code = 0x20002;
        graph_error(g->err_handle, &err, msg_set_video_not_playing);
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
        return -1;
    }
    TRACEL(0, fmt_set_video_rects, w->flags & 1, w->src_x, w->src_y, w->src_w, w->src_h, w->dst_x, w->dst_y, w->dst_w,
           w->dst_h);
    hr = render_mgr->set_zoom_rect(w->flags & 1, w->src_x, w->src_y, w->src_w, w->src_h, w->dst_x, w->dst_y, w->dst_w,
                                   w->dst_h);
    if (nv_failed(hr)) {
        TRACEL(0, fmt_line, msg_set_zoom_failed);
    }
    g->video_flags = w->flags;
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return 0;
}

int discplayer_get_video_info(struct iom_graph *g, struct dp_video_info *vi)
{
    struct graph_err err;

    TRACEL(0, fmt_line, msg_video_info);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 3180);
    if (!nv_io_busy(g->clock)) {
        TRACEL(0, fmt_line, msg_not_playing);
        memset(&err, 0, 16);
        err.code = 0x20002;
        graph_error(g->err_handle, &err, msg_video_info_failed);
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
        return -1;
    }
    vi->width = g->video.width;
    vi->height = g->video.height;
    vi->aspect_x = g->video.aspect_x;
    vi->aspect_y = g->video.aspect_y;
    vi->xc = g->x220;
    vi->screen_w = 800;
    vi->screen_h = 480;
    vi->mode = (g->video_flags & 1) ? 23 : 7;
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return 0;
}

int discplayer_get_one(void *x, int *v)
{
    *v = 1;
    return 0;
}

void *discplayer_nav_create(void *x)
{
    int *p;

    p = (int *)calloc(1, 4);
    TRACEL(0, fmt_nav_created, p);
    return p;
}

void discplayer_nav_destroy(void *p)
{
    free(p);
}
