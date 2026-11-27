/* asmtree-cflags: -O0 -fomit-frame-pointer */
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

struct video_ar {
    short x;
    short y;
};

extern int video_sizes[4][2] __asm__("d_082c46bc");
extern struct video_ar video_ars[4] __asm__("d_082c46dc");

struct video_event {
    int width;
    int height;
    short ar_x;
    short ar_y;
    int x0c;
    int x10;
};

struct pml_event {
    char pad[0x10];
    int x10;
    char pad1[0x20 - 0x14];
    unsigned audio_streams;
    unsigned audio_stream;
    char pad2[0x30 - 0x28];
    unsigned angles;
    int angle;
    char pad3[0x50 - 0x38];
    int x50;
    int x54;
};

struct iom_graph {
    int x0;
    int x4;
    int x8;
    int xc;
    void *owner;
    int x14;
    char gr_mutex[8];
    char pad[0xf4 - 32];
    int title;
    unsigned char angles;
    signed char angle;
    unsigned char x_fa;
    char pad2[0x1b8 - 0xfb];
    struct pml_event ev;
    struct video_event video;
};

struct dp_nav {
    char pad[40];
    unsigned audio_stream;
    unsigned audio_streams;
    char pad2[0xb0a8 - 48];
    struct iom_graph *graph;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_gr_mutex[] __asm__("s_0829c9c0");
extern const char str_on_audio[] __asm__("s_0829c9d8");
extern const char msg_on_audio[] __asm__("s_0829c9e0");
extern const char msg_audio_streams[] __asm__("s_0829c9f8");
extern const char msg_on_audio_end[] __asm__("s_0829ca34");
extern const char msg_on_video[] __asm__("s_0829ca40");
extern const char msg_ar_index[] __asm__("s_0829ca48");
extern const char msg_on_video_end[] __asm__("s_0829ca80");
extern const char msg_on_angle[] __asm__("s_0829ca8c");
extern const char msg_on_angle_end[] __asm__("s_0829ca94");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
}
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
int vattr_aspect(void *v) __asm__("FUN_0812c5e0");
int vattr_size(void *v) __asm__("FUN_0812c680");
int vattr_mode(void *v) __asm__("FUN_0812c5c0");

void dp_on_audio(struct dp_nav *n, unsigned stream, unsigned streams, int x) __asm__("FUN_0806576c");
void dp_on_video(struct dp_nav *n, void *v, int x) __asm__("FUN_08065948");
void dp_on_angle(struct dp_nav *n, int x, int angle, int angles, int fa) __asm__("FUN_08065b6c");

void dp_on_audio(struct dp_nav *n, unsigned stream, unsigned streams, int x)
{
    TRACE0(msg_on_audio);
    dp_mutex_lock(n->graph->gr_mutex, msg_gr_mutex, src_file, 679);
    n->graph->ev.audio_stream = n->audio_stream = stream;
    n->graph->ev.audio_streams = n->audio_streams = streams;
    TRACE(msg_audio_streams, str_on_audio, stream, streams);
    n->graph->ev.x50 = 16;
    nv_emit(n->graph->owner, 11, &n->graph->ev, 88);
    dp_mutex_unlock(n->graph->gr_mutex, msg_gr_mutex);
    TRACE(fmt_line, msg_on_audio_end);
}

void dp_on_video(struct dp_nav *n, void *v, int x)
{
    int ar;
    int size;

    TRACE(fmt_line, msg_on_video);
    ar = vattr_aspect(v);
    size = vattr_size(v);
    n->graph->video.x0c = x;
    n->graph->video.x10 = vattr_mode(v);
    if (size <= 3) {
        n->graph->video.width = video_sizes[size][0];
        n->graph->video.height = video_sizes[size][1];
    }
    TRACE(msg_ar_index, ar);
    if (ar <= 3) {
        n->graph->video.ar_x = video_ars[ar].x;
        n->graph->video.ar_y = video_ars[ar].y;
    }
    nv_emit(n->graph->owner, 12, &n->graph->video, 12);
    TRACE(fmt_line, msg_on_video_end);
}

void dp_on_angle(struct dp_nav *n, int x, int angle, int angles, int fa)
{
    TRACE(fmt_line, msg_on_angle);
    dp_mutex_lock(n->graph->gr_mutex, msg_gr_mutex, src_file, 732);
    n->graph->title = n->graph->ev.x10;
    n->graph->x_fa = fa;
    n->graph->ev.angles = n->graph->angles = angles;
    n->graph->ev.angle = n->graph->angle = angle;
    n->graph->ev.x50 = 8;
    nv_emit(n->graph->owner, 11, &n->graph->ev, 88);
    dp_mutex_unlock(n->graph->gr_mutex, msg_gr_mutex);
    TRACE(fmt_line, msg_on_angle_end);
}
