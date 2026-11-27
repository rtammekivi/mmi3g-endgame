/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: memset=0x08045954 */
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

struct dp_audio_stream {
    unsigned char lang[2];
    unsigned char coding;
    unsigned char ext;
    unsigned char channels;
    unsigned char x5;
};

struct dp_audio_info {
    int x0;
    unsigned char count;
    unsigned char current;
    struct dp_audio_stream streams[8];
};

struct dp_sp_stream {
    unsigned char lang[2];
    unsigned char x2;
};

struct dp_sp_info {
    int title;
    unsigned char count;
    unsigned char current;
    struct dp_sp_stream streams[32];
};

struct dvd_nav {
    char pad[0x20];
    char vts[0x2c - 0x20];
    unsigned audio_count;
    char pad1[0x34 - 0x30];
    unsigned sp_count;
};

struct dp_chapter {
    int title;
    int chapter;
};

struct dp_event {
    char pad[0x10];
    int title;
    char pad1[0x24 - 0x14];
    int audio_stream;
    char pad2[0x2c - 0x28];
    int sp;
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
    char pad[0x84 - 0x30];
    char clock[0xd0 - 0x84];
    struct dp_chapter chapter;
    char pad1[0x1b8 - 0xd8];
    struct dp_event ev;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829eef4");
extern const char msg_audio_info_in[] __asm__("s_0829f0f0");
extern const char msg_audio_info_ready[] __asm__("s_0829f10c");
extern const char fmt_audio_current[] __asm__("s_0829f128");
extern const char fmt_audio_stream[] __asm__("s_0829f158");
extern const char msg_audio_title_mismatch[] __asm__("s_0829f184");
extern const char msg_audio_info_out[] __asm__("s_0829f1bc");
extern const char msg_sp_info_in[] __asm__("s_0829f1d8");
extern const char fmt_sp_info_title[] __asm__("s_0829f1fc");
extern const char msg_sp_title_mismatch[] __asm__("s_0829f23c");
extern const char msg_sp_info_out[] __asm__("s_0829f278");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *d, int c, unsigned n);
}
void graph_error(void *h, struct graph_err *e, const char *msg, ...) __asm__("FUN_0807c5e0");
int nv_io_busy(void *p) __asm__("FUN_0807774c");
struct dvd_nav *dp_nav(void *p) __asm__("FUN_08077c98");
char *dvd_audio_attr(void *d, unsigned i) __asm__("FUN_0806525c");
unsigned short audio_attr_lang(char *a) __asm__("FUN_0812c920");
unsigned char audio_attr_coding(char *a) __asm__("FUN_0812c940");
unsigned char audio_attr_channels(char *a) __asm__("FUN_0812c900");
unsigned char audio_attr_ext(char *a) __asm__("FUN_0812c860");
char *dvd_sp_attr(void *d, unsigned i) __asm__("FUN_08065324");
unsigned short sp_attr_lang(char *a) __asm__("FUN_0812cac0");
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

int discplayer_get_audio_info(struct iom_graph *g, int title, struct dp_audio_info *ai) __asm__("FUN_08072cc4");
int discplayer_get_subtitle_info(struct iom_graph *g, int title, struct dp_sp_info *si) __asm__("FUN_080731b4");

int discplayer_get_audio_info(struct iom_graph *g, int title, struct dp_audio_info *ai)
{
    int r;
    unsigned i;
    char *attr;
    unsigned short lang;
    struct graph_err err;

    r = 0;
    TRACEL(2, fmt_line, msg_audio_info_in);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 2583);
    if (nv_io_busy(g->clock) && dp_nav(g->clock)->audio_count <= 7) {
        if (title == 0 || g->chapter.title == title) {
            TRACEL(2, fmt_line, msg_audio_info_ready);
            ai->count = dp_nav(g->clock)->audio_count;
            TRACEL(2, fmt_audio_current, g->ev.audio_stream, g->ev.audio_stream);
            ai->current = g->ev.audio_stream;
            for (i = 0; i < dp_nav(g->clock)->audio_count; i++) {
                TRACEL(2, fmt_audio_stream, i, dp_nav(g->clock)->audio_count);
                attr = dvd_audio_attr(dp_nav(g->clock)->vts, i);
                if (attr) {
                    lang = audio_attr_lang(attr);
                    if (lang) {
                        ai->streams[i].lang[0] = lang >> 8;
                        ai->streams[i].lang[1] = lang;
                        ai->streams[i].coding = audio_attr_coding(attr + i * 6);
                        ai->streams[i].channels = audio_attr_channels(attr + i * 6);
                        ai->streams[i].ext = audio_attr_ext(attr + i * 6);
                    } else
                        ai->streams[i].lang[0] = ai->streams[i].lang[1] = 0;
                } else
                    ai->streams[i].lang[0] = ai->streams[i].lang[1] = 0;
            }
        } else {
            memset(&err, 0, 16);
            err.code = r = 0x30005;
            graph_error(g->err_handle, &err, msg_audio_title_mismatch, title, g->chapter.title);
            r = -1;
        }
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    TRACEL(2, fmt_line, msg_audio_info_out);
    return r;
}

int discplayer_get_subtitle_info(struct iom_graph *g, int title, struct dp_sp_info *si)
{
    int r;
    unsigned i;
    char *attr;
    unsigned short lang;
    struct graph_err err;

    r = 0;
    TRACEL(2, fmt_line, msg_sp_info_in);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 2628);
    TRACEL(2, fmt_sp_info_title, title);
    if (nv_io_busy(g->clock) && dp_nav(g->clock)->sp_count <= 31) {
        if (title == 0 || g->chapter.title == title) {
            si->title = g->ev.title;
            si->count = dp_nav(g->clock)->sp_count;
            si->current = g->ev.sp;
            for (i = 0; i < dp_nav(g->clock)->sp_count; i++) {
                attr = dvd_sp_attr(dp_nav(g->clock)->vts, i);
                if (attr) {
                    lang = sp_attr_lang(attr);
                    if (lang) {
                        si->streams[i].lang[0] = lang >> 8;
                        si->streams[i].lang[1] = lang;
                    } else
                        si->streams[i].lang[0] = si->streams[i].lang[1] = 0;
                } else
                    si->streams[i].lang[0] = si->streams[i].lang[1] = 0;
            }
        } else {
            memset(&err, 0, 16);
            err.code = r = 0x30005;
            graph_error(g->err_handle, &err, msg_sp_title_mismatch, title, g->chapter.title);
            r = -1;
        }
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    TRACEL(2, fmt_line, msg_sp_info_out);
    return r;
}
