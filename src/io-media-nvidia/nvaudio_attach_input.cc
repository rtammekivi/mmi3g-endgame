/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZN6nv_uniC1EPKci=0x080b60a0 _ZN6nv_uniD1Ev=0x08062e08 __gxx_personality_sj0=0x08045c24 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(lvl, fmt, ...) \
    if (DBG->verbose > (lvl)) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), ##__VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct nv_player {
    char pad[28];
    int active;
};

struct nv_graph {
    char pad0[20];
    char stop_mutex[8];
    char gr_mutex[8];
    char pad1[0x50 - 36];
    int state;
    char pad2[0x58 - 0x54];
    long long input;
    char pad3[0x70 - 0x60];
    struct nv_player *player;
    char pad4[0x90 - 0x74];
    int speed;
    int pending_speed;
    long long next_input;
    char pad5[0xd0 - 0xa0];
    char *next_path;
    char pad6[0xe4 - 0xd4];
    char *current;
    unsigned current_flags;
    char pad7[0x124 - 0xec];
    int format;
    unsigned flags;
};

struct nv_uni {
    nv_uni(const char *path, int len);
    ~nv_uni();
    void *p;
};

extern "C" {
namespace std {
typedef unsigned int size_t;
void *memset(void *s, int c, size_t n);
long time(long *t);
char *ctime(const long *t);
int printf(const char *fmt, ...);
int strncmp(const char *a, const char *b, size_t n);
char *strcpy(char *d, const char *s);
void *malloc(size_t n);
void free(void *p);
int atoi(const char *s);
}
int pthread_self(void);
int snprintf(char *s, std::size_t n, const char *fmt, ...);
int strnicmp(const char *a, const char *b, std::size_t n);
char *strdup(const char *s);
int access(const char *path, int mode);
int *__get_errno_ptr(void) __attribute__((__const__));
}
using std::memset;
using std::time;
using std::ctime;
using std::printf;
using std::strncmp;
using std::strcpy;
using std::malloc;
using std::free;
using std::atoi;

extern const char fmt_trace[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char str_stop_mutex[] __asm__("s_082985e8");
extern const char str_gr_mutex[] __asm__("s_08298f58");
extern const char str_wms[] __asm__("s_0829862c");
extern const char msg_attach_input[] __asm__("s_0829a738");
extern const char fmt_attaching[] __asm__("s_0829a748");
extern const char str_file[] __asm__("s_0829a788");
extern const char str_cdda[] __asm__("s_0829a790");
extern const char str_sbc[] __asm__("s_0829a798");
extern const char fmt_target_url[] __asm__("s_0829a7a0");
extern const char msg_format_cdda[] __asm__("s_0829a7e0");
extern const char fmt_no_memory[] __asm__("s_0829a804");
extern const char fmt_cda_track[] __asm__("s_0829a828");
extern const char fmt_refactored_cdda[] __asm__("s_0829a840");
extern const char fmt_bluetooth_url[] __asm__("s_0829a87c");
extern const char fmt_no_bluetooth[] __asm__("s_0829a8a4");
extern const char msg_format_sbc[] __asm__("s_0829a8cc");
extern const char fmt_does_not_exist[] __asm__("s_0829a8f0");
extern const char fmt_no_read[] __asm__("s_0829a914");
extern const char fmt_uni_filename[] __asm__("s_0829a934");
extern const char fmt_media_type[] __asm__("s_0829a958");
extern const char fmt_unknown_media[] __asm__("s_0829a98c");
extern const char msg_pre_gapless[] __asm__("s_0829a9b8");
extern const char msg_pre_cdda[] __asm__("s_0829a9d8");
extern const char msg_about_to_ref[] __asm__("s_0829a9f4");
extern const char fmt_gr_is[] __asm__("s_0829aa1c");
extern const char fmt_input_url_p[] __asm__("s_0829aa38");
extern const char fmt_current_flags[] __asm__("s_0829aa70");
extern const char fmt_input_url_s[] __asm__("s_0829aad0");
extern const char str_empty[] __asm__("s_0829ab04");
extern const char msg_set_gapless[] __asm__("s_0829ab08");
extern const char msg_clear_gapless[] __asm__("s_0829ab20");
extern const char fmt_speed[] __asm__("s_0829ab38");

int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
void nv_path_squash(char *s) __asm__("FUN_0804fc94");
char *nv_strchr(char *s, int c) __asm__("FUN_08062db8");
char *nv_strrchr(char *s, int c) __asm__("FUN_08062de0");
void nv_dev_event(void *d, int code, const char *fmt, ...) __asm__("FUN_08056080");
int wms_bt_rate(const char *url, int x) __asm__("FUN_0805e828");
int nv_uni_media_type(nv_uni *f, int *type) __asm__("FUN_080bbee0");
int nv_failed(int r) __asm__("FUN_0804f7ec");

int attach_input(struct nv_graph *gr, const char *name, long long input) __asm__("FUN_0805d66c");

int attach_input(struct nv_graph *gr, const char *name, long long input)
{
    char *buf;
    char *url;
    int hr;
    int cdda = 0;
    int wms = 0;
    int sbc = 0;
    int err[4];
    int type;
    char *p;
    int n;

    TRACE(0, fmt_trace, msg_attach_input);
    memset(err, 0, sizeof err);
    err[0] = 0x80002;
    nv_lock(gr->stop_mutex, str_stop_mutex, src_file, 0x9f0);
    nv_lock(gr->gr_mutex, str_gr_mutex, src_file, 0x9f1);
    gr->flags &= ~4;
    url = strdup(name);
    nv_path_squash(url);
    TRACE(0, fmt_attaching, input, url);
    if (strncmp(url, str_file, 5) == 0 || (cdda = !strnicmp(url, str_cdda, 5)) ||
        (sbc = !strnicmp(url, str_sbc, 4)) || (wms = !strnicmp(url, str_wms, 4))) {
        strcpy(url, nv_strchr(url, ':') + 1);
        TRACE(0, fmt_target_url, cdda, wms, sbc, url);
    }
    if (cdda) {
        TRACE(0, fmt_trace, msg_format_cdda);
        type = 4;
        gr->flags |= 4;
        p = nv_strrchr(url, '/');
        if (p) {
            buf = (char *)malloc(50);
            if (buf == 0) {
                nv_dev_event(gr, 0x40001, fmt_no_memory, url);
                nv_unlock(gr->gr_mutex, str_gr_mutex);
                nv_unlock(gr->stop_mutex, str_stop_mutex);
                return -1;
            }
            snprintf(buf, 50, fmt_cda_track, n = atoi(p + 1) - 1);
            free(url);
            url = buf;
            TRACE(0, fmt_refactored_cdda, url, input);
        }
    } else if (wms) {
        type = 40;
        TRACE(0, fmt_bluetooth_url, url);
        if (wms_bt_rate(url, 0) < 0) {
            nv_dev_event(gr, 0x40001, fmt_no_bluetooth, url);
            nv_unlock(gr->gr_mutex, str_gr_mutex);
            nv_unlock(gr->stop_mutex, str_stop_mutex);
            return -1;
        }
    } else if (sbc) {
        TRACE(0, fmt_trace, msg_format_sbc);
        type = 36;
    } else {
        if (access(url, 4) != 0) {
            if (*__get_errno_ptr() == 2)
                nv_dev_event(gr, 0x40001, fmt_does_not_exist, url);
            else
                nv_dev_event(gr, 0x50001, fmt_no_read, url);
            free(url);
            nv_unlock(gr->gr_mutex, str_gr_mutex);
            nv_unlock(gr->stop_mutex, str_stop_mutex);
            return -1;
        }
        TRACE(0, fmt_uni_filename, url);
        nv_uni f(url, -1);
        TRACE(0, fmt_media_type);
        hr = nv_uni_media_type(&f, &type);
        if (nv_failed(hr)) {
            nv_dev_event(gr, 0x10004, fmt_unknown_media, url);
            nv_unlock(gr->gr_mutex, str_gr_mutex);
            nv_unlock(gr->stop_mutex, str_stop_mutex);
            return -1;
        }
    }
    TRACE(3, fmt_trace, msg_pre_gapless);
    gr->flags &= ~0x20000;
    TRACE(3, fmt_trace, msg_pre_cdda);
    if (gr->player->active) {
        TRACE(3, fmt_trace, msg_about_to_ref);
        TRACE(3, fmt_gr_is, gr);
        TRACE(3, fmt_input_url_p, url, gr->current);
        TRACE(3, fmt_current_flags, gr->current_flags & 4, cdda, atoi(nv_strrchr(gr->current, 'k') + 1) + 1,
              atoi(nv_strrchr(url, 'k') + 1), gr->current);
        TRACE(3, fmt_input_url_s, url ? url : str_empty, gr->current ? gr->current : str_empty);
        if (gr->current && (gr->current_flags & 4) &&
            ((gr->speed >= 0 && cdda &&
              atoi(nv_strrchr(url, 'k') + 1) == atoi(nv_strrchr(gr->current, 'k') + 1) + 1) ||
             (gr->speed < 0 && cdda &&
              atoi(nv_strrchr(url, 'k') + 1) == atoi(nv_strrchr(gr->current, 'k') + 1) - 1))) {
            gr->flags |= 0x20000;
            TRACE(0, fmt_trace, msg_set_gapless);
        } else if (gr->flags & 0x20000) {
            gr->flags &= ~0x20000;
            TRACE(0, fmt_trace, msg_clear_gapless);
        }
    }
    gr->format = type;
    free(gr->next_path);
    gr->next_path = url;
    gr->input = input;
    if (gr->state <= 1)
        gr->next_input = input;
    gr->flags |= 0x80000;
    gr->speed = gr->pending_speed;
    TRACE(0, fmt_speed, gr->speed);
    nv_unlock(gr->gr_mutex, str_gr_mutex);
    nv_unlock(gr->stop_mutex, str_stop_mutex);
    return 0;
}

__asm__(".set _ZN6nv_uniC1EPKci, FUN_080b60a0\n.set _ZN6nv_uniD1Ev, FUN_08062e08");
