/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: pthread_create=0x08045090 */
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

struct pml_event {
    int uop;
    int uop_x;
    int uop_y;
    unsigned domain;
    int title;
    int chapter;
    unsigned long long pos;
    char pad1[0x50 - 0x20];
    int x50;
    int x54;
};

struct dp_title_info {
    int x0;
    int chapters;
    int x8;
    unsigned long long length;
    int title;
    int chapter;
    unsigned long long pos;
    unsigned long long dur;
    char pad[0x38 - 0x2c];
    int cur_title;
};

struct dp_status {
    int x0;
    int x4;
    unsigned mode;
    int code;
    int x10;
    int x14;
};

struct iom_graph {
    int x0;
    int x4;
    int x8;
    int xc;
    void *owner;
    int x14;
    char gr_mutex[8];
    char pad[56 - 32];
    int play_thread;
    char pad0[0x7c - 60];
    unsigned state;
    char pad1[0xbc - 0x80];
    struct dp_title_info info;
    char pad2[0x1a0 - 0xbc - sizeof(struct dp_title_info)];
    struct dp_status status;
    struct pml_event ev;
};

struct dp_nav {
    char pad[36];
    int chapter;
    char pad1[0xb0a8 - 40];
    struct iom_graph *graph;
};

extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_on_title[] __asm__("s_0829d040");
extern const char msg_title_event[] __asm__("s_0829d048");
extern const char msg_title_info[] __asm__("s_0829d084");
extern const char msg_on_title_end[] __asm__("s_0829d0c4");
extern const char msg_on_chapter[] __asm__("s_0829d0d0");
extern const char str_yes[] __asm__("s_0829d118");
extern const char str_no[] __asm__("s_0829d11c");
extern const char msg_assuming_dvd_audio[] __asm__("s_0829d120");
extern const char msg_chapter_start[] __asm__("s_0829d144");
extern const char msg_chapter_event[] __asm__("s_0829d170");
extern const char msg_on_chapter_end[] __asm__("s_0829d1a8");
extern const char msg_on_dvd_menu[] __asm__("s_0829d1b4");
extern const char msg_dvd_menu_suppressed[] __asm__("s_0829d1f0");
extern const char msg_dvd_read_err[] __asm__("s_0829d244");
extern const char msg_cdda_read_err[] __asm__("s_0829d290");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_create(int *t, void *attr, void *(*fn)(void *), void *arg);
}
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
unsigned nv_time_seconds(void *t) __asm__("FUN_08113440");

void *dp_async_play(void *arg) __asm__("FUN_080663f4");

void dp_on_title(struct dp_nav *n, int title, int chapter, int chapters, void *length) __asm__("FUN_080674c8");
void dp_on_chapter(struct dp_nav *n, int chapter, int x, void *length, void *start) __asm__("FUN_08067760");
int dp_on_dvd_menu(struct dp_nav *n) __asm__("FUN_08067d58");
int dp_on_drive_read_err(struct dp_nav *n, int media, unsigned char sk, unsigned char asc, unsigned char ascq, int *action) __asm__("FUN_08067e7c");

void dp_on_title(struct dp_nav *n, int title, int chapter, int chapters, void *length)
{
    TRACE(fmt_line, msg_on_title);
    if (title != n->graph->info.title) {
        n->graph->state |= 0x40;
        n->chapter = chapter;
        n->graph->info.title = n->graph->ev.title = n->graph->info.cur_title = n->graph->info.title = title;
        n->graph->ev.x50 = 2;
        n->graph->info.chapters = chapters;
        n->graph->info.length = nv_time_seconds(length) * 1000;
        TRACE(fmt_line, msg_title_event);
        nv_emit(n->graph->owner, 11, &n->graph->ev, 88);
    }
    TRACE(msg_title_info, title, chapters, nv_time_seconds(length));
    TRACE(fmt_line, msg_on_title_end);
}

void dp_on_chapter(struct dp_nav *n, int chapter, int x, void *length, void *start)
{
    unsigned long long pos;

    pos = nv_time_seconds(start) * 1000;
    TRACE(msg_on_chapter, chapter, n->graph->info.title, (n->graph->state & 4) ? str_yes : str_no, n->graph->status.code);
    if ((n->graph->state & 4) && n->graph->status.code != 1000 && n->graph->status.code != 0 &&
        (chapter != n->graph->info.chapter || n->graph->info.pos != pos || (n->graph->state & 0x40))) {
        TRACE(fmt_line, msg_assuming_dvd_audio);
        if (n->graph->status.code > 1000) {
            n->graph->info.pos = pos;
            n->graph->ev.pos = n->graph->info.pos;
            TRACE(msg_chapter_start, n->graph->info.pos);
            n->graph->info.dur = nv_time_seconds(length) * 1000;
            n->graph->info.chapter = chapter;
            n->graph->ev.chapter = chapter;
            TRACE(fmt_line, msg_chapter_event);
            n->graph->ev.x50 = 4;
            nv_emit(n->graph->owner, 11, &n->graph->ev, 88);
        }
        if (n->graph->play_thread == -1)
            pthread_create(&n->graph->play_thread, 0, dp_async_play, n->graph);
    } else {
        n->graph->info.pos = nv_time_seconds(start) * 1000;
        n->graph->ev.pos = pos;
        TRACE(msg_chapter_start, n->graph->info.pos);
        n->graph->info.dur = nv_time_seconds(length) * 1000;
        n->graph->info.chapter = chapter;
        n->graph->ev.chapter = chapter;
        TRACE(fmt_line, msg_chapter_event);
        n->graph->ev.x50 = 4;
        nv_emit(n->graph->owner, 11, &n->graph->ev, 88);
    }
    n->graph->state &= ~0x40;
    TRACE(fmt_line, msg_on_chapter_end);
}

int dp_on_dvd_menu(struct dp_nav *n)
{
    if (n->graph->ev.domain <= 4) {
        TRACE(fmt_line, msg_on_dvd_menu);
        n->graph->ev.x50 = 128;
        nv_emit(n->graph->owner, 11, &n->graph->ev, 88);
    } else {
        TRACE(fmt_line, msg_dvd_menu_suppressed);
    }
    return 0;
}

int dp_on_drive_read_err(struct dp_nav *n, int media, unsigned char sk, unsigned char asc, unsigned char ascq, int *action)
{
    switch (media) {
    case 1:
        printf(msg_dvd_read_err, sk, asc, ascq);
        *action = 3;
        break;
    case 0:
        *action = 2;
        printf(msg_cdda_read_err, sk, asc, ascq);
        break;
    }
    if (sk == 2 && asc == 4 && (ascq == 0 || ascq == 2))
        *action = 0;
    return 0;
}
